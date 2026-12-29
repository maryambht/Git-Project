#include "ResetService.h"
#include "../exception/VcsException.h"

ResetService::ResetService(Repository& repo, RepositoryStorage& storage, WorkspaceService& workspace)
    : repo(repo), storage(storage), workspace(workspace) {
}

// Exact id first; otherwise a unique prefix (>=4 chars) is resolved to its full id.
Commit* ResetService::findCommit(const string& idOrPrefix) {
    if (idOrPrefix.empty()) return NULL;
    Commit* exact = repo.getCommits().search(idOrPrefix);
    if (exact) return exact;
    if (idOrPrefix.size() < 4) return NULL;
    MyArrayList<Commit*> all; repo.getCommits().getAll(all);
    Commit* found = NULL;
    for (int i = 0; i < all.size(); i++) {
        const string& id = all.get(i)->getCommitHash();
        if (id.compare(0, idOrPrefix.size(), idOrPrefix) != 0) continue;
        if (found) throw VcsException("commit id is ambiguous: " + idOrPrefix);
        found = all.get(i);
    }
    return found;
}

bool ResetService::isInParentChain(const string& startId, const string& wantedId) {
    string cur = startId;
    while (!cur.empty()) {
        if (cur == wantedId) return true;
        Commit* c = repo.getCommits().search(cur);
        if (!c) break;
        cur = c->getParentHash();
    }
    return false;
}

// ALL reset/undo preconditions in one place.
//   reset: targetMustBeAncestor = true  (target must be in HEAD history)
//   undo : targetMustBeAncestor = false (restored tip may be a descendant, e.g. undo of a reset)
void ResetService::checkCondition(const string& targetTip, bool targetMustBeAncestor, const string& currentTip) {
    workspace.checkRepositoryExists();
    if (repo.isHeadDetached()) throw VcsException("cannot reset in detached HEAD");
    if (repo.isMerging()) throw VcsException("merge in progress, resolve conflicts first");
    if (!repo.getRefTable().hasBranch(repo.getCurrentBranchName()))
        throw VcsException("current branch not found: " + repo.getCurrentBranchName());
    if (targetTip.empty()) throw VcsException("target commit is empty");
    if (targetMustBeAncestor && !isInParentChain(currentTip, targetTip))
        throw VcsException("target commit is not an ancestor of HEAD: " + targetTip);
    BranchTree::BranchNode* active = repo.getBranchTree().findBranch(repo.getCurrentBranchName());
    if (active) {
        for (int i = 0; i < active->children.size(); i++) {
            string fork = active->children.get(i)->forkCommitId;
            if (!fork.empty() && !isInParentChain(targetTip, fork))
                throw VcsException("target commit is before fork point of branch " + active->children.get(i)->name + ": " + fork);
        }
    }
}


void ResetService::rebuildBranch(const string& branchName, const string& targetTip) {
    BranchTree::BranchNode* node = repo.getBranchTree().findBranch(branchName);
    if (!node) throw VcsException("branch not found: " + branchName);

    if (node->parent) {
        string fork = targetTip;
        while (!fork.empty()) {
            BranchTree::BranchNode* p = node->parent;
            while (p && !p->commits.search(fork)) p = p->parent;
            if (p) break;
            Commit* c = repo.getCommits().search(fork);
            if (!c) throw VcsException("commit not found while rebuilding branch history: " + fork);
            fork = c->getParentHash();
        }
        node->forkCommitId = fork;
    }


    MyArrayList<string> newestFirst;
    string cur = targetTip;
    while (!cur.empty() && cur != node->forkCommitId) {
        Commit* c = repo.getCommits().search(cur);
        if (!c) throw VcsException("commit not found while rebuilding branch history: " + cur);
        newestFirst.add(cur);
        cur = c->getParentHash();
    }
    MyArrayList<string> oldestFirst;
    for (int i = newestFirst.size() - 1; i >= 0; i--) oldestFirst.add(newestFirst.get(i));
    repo.getBranchTree().rebuildBranchCommits(branchName, oldestFirst);
    repo.getRefTable().setBranchCommitId(branchName, targetTip);
}
// Staged entries were described against the old HEAD; describe them against the new one.
void ResetService::refreshStaging(Commit* head) {
    MyArrayList<string> keys; MyArrayList<StagedFile> values;
    repo.getStaging().getAll(keys, values);
    for (int i = 0; i < keys.size(); i++) {
        TrackedFile* inHead = head->getFiles().search(keys.get(i));
        string hash = values.get(i).getFileHash();
        bool deleted = values.get(i).isDeleted();
        repo.getStaging().remove(keys.get(i));
        if (deleted && !inHead) continue;
        if (!deleted && inHead && inHead->getFileHash() == hash) continue;
        ChangeType::Type type = deleted ? ChangeType::DELETED
            : (inHead ? ChangeType::MODIFIED : ChangeType::ADDED);
        repo.getStaging().add(StagedFile(keys.get(i), ChangeType(type), hash));
    }
}


string ResetService::reset(ResetMode mode, const string& target) {
    string branch = repo.getCurrentBranchName();
    string oldTip = repo.getCurrentCommitId();
    Commit* targetCommit = findCommit(target);
    if (!targetCommit) throw VcsException("commit not found: " + target);
    string targetTip = targetCommit->getCommitHash();
    checkCondition(targetTip, true, oldTip);
    repo.recordUndo(branch, oldTip);

    if (mode == RESET_SOFT) {
        // Only move the pointer. Stage the diff targetTip -> oldTip, i.e. the OLD tip's
        // content, so it differs from the new HEAD (target) and is ready to commit.
        // (Real git --soft leaves the index untouched; before a reset it normally equals
        // oldTip.) Working Area untouched.
        Commit* oldCommit = oldTip.empty() ? NULL : repo.getCommits().search(oldTip);
        if (oldCommit) {
            MyArrayList<string> ok; MyArrayList<TrackedFile> ov;
            oldCommit->getFiles().inorder(ok, ov);
            for (int i = 0; i < ok.size(); i++) {
                TrackedFile* targetF = targetCommit->getFiles().search(ok.get(i));
                if (targetF && targetF->getFileHash() == ov.get(i).getFileHash()) continue;
                if (repo.getStaging().search(ok.get(i))) continue;   // keep what the user staged

                storage.writeStagedFile(ok.get(i), workspace.readCommitContent(oldTip, ok.get(i)));

                repo.getStaging().add(StagedFile(ok.get(i),
                    ChangeType(targetF ? ChangeType::MODIFIED : ChangeType::ADDED), ov.get(i).getFileHash()));
            }
            // Files present in target but absent in oldTip: staged as DELETED vs new HEAD.
            MyArrayList<string> tk; MyArrayList<TrackedFile> tv;
            targetCommit->getFiles().inorder(tk, tv);
            for (int i = 0; i < tk.size(); i++) {
                if (oldCommit->getFiles().search(tk.get(i))) continue;

                if (repo.getStaging().search(tk.get(i))) continue;

                repo.getStaging().add(StagedFile(tk.get(i), ChangeType(ChangeType::DELETED), tv.get(i).getFileHash()));
            }
        }

        refreshStaging(targetCommit);

        rebuildBranch(branch, targetTip);
    }
    else if (mode == RESET_MIXED) {
        // Move pointer and clear staging; Working Area untouched (diffs show as Modified/Untracked).
        repo.getStaging().clear();
        storage.clearStagedFiles();
        rebuildBranch(branch, targetTip);
    }
    else { // RESET_HARD
        // Move pointer, clear staging, replace tracked Working Area files with target versions.
        repo.getStaging().clear();
        storage.clearStagedFiles();
        workspace.checkoutFiles(oldTip, targetTip);
        rebuildBranch(branch, targetTip);
    }
    storage.save(repo);
    return targetTip;
}

string ResetService::undo(string& branchOut) {
    if (repo.getUndoStack().isEmpty()) throw VcsException("nothing to undo");

    if (repo.isHeadDetached()) throw VcsException("cannot reset in detached HEAD");

    UndoRecord entry = repo.getUndoStack().top();
    if (entry.branch != repo.getCurrentBranchName())
        throw VcsException("undo is only allowed on branch " + entry.branch + ", current branch is " + repo.getCurrentBranchName());
    if (entry.commitId.empty())
        throw VcsException("cannot undo: branch " + entry.branch + " had no commit before that operation");
    string oldTip = repo.getCurrentCommitId();
    checkCondition(entry.commitId, false, oldTip);
    // hard behaviour, without recording this operation in the stack.
    // Pop only after the restore succeeds, so a failure does not lose the record.
    repo.getStaging().clear();
    storage.clearStagedFiles();
    workspace.checkoutFiles(oldTip, entry.commitId);
    rebuildBranch(entry.branch, entry.commitId);
    repo.getUndoStack().pop();
    storage.save(repo);
    branchOut = entry.branch;
    return entry.commitId;
}
