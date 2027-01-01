#include "CommitService.h"
#include <chrono>
#include "../algorithms/Hasher.h"
#include "../exception/VcsException.h"

CommitService::CommitService(Repository& repo, RepositoryStorage& storage): repo(repo), storage(storage) {
}

long long CommitService::getCurrentTimestamp() {
    return chrono::duration_cast<chrono::milliseconds>( chrono::system_clock::now().time_since_epoch() ).count();
}

string CommitService::getCommitAuthor() {
    return repo.getConfig().getUserName() + " <" + repo.getConfig().getUserEmail() + ">";
}

void CommitService::addUnchangedFiles( Commit* parent,const string& parentId, MyArrayList<TrackedFile>& files) {
    if (parent == NULL)
        return;

    MyArrayList<string> keys;
    MyArrayList<TrackedFile> values;

    parent->getFiles().inorder(keys, values);

    for (int i = 0; i < keys.size(); i++) {
        if (repo.getStaging().search(keys.get(i)) != NULL)
            continue;

        string source = (values.get(i).getStorageType() == PHYSICAL)
            ? parentId
            : values.get(i).getSourceCommitId();

        files.add(TrackedFile( keys.get(i), values.get(i).getFileHash(),source ));
    }
}

void CommitService::collectStagedFiles(
    MyArrayList<StagedFile>& staged,
    MyArrayList<TrackedFile>& files
) {
    for (int i = 0; i < staged.size(); i++) {
        if (staged.get(i).isDeleted())
            continue;

        files.add(TrackedFile( staged.get(i).getRelativePath(),  staged.get(i).getFileHash()));
    }
}

void CommitService::storeStagedFiles(const string& commitId,MyArrayList<StagedFile>& staged) {
    for (int i = 0; i < staged.size(); i++) {
        if (staged.get(i).isDeleted())
            continue;

        const string& path = staged.get(i).getRelativePath();
        string content = storage.readStagedFile(path);

        storage.writeCommitFile(commitId, path, content);
    }
}
void CommitService::checkCanCommit() {
    if (!storage.repositoryExists()) throw VcsException("repository does not exist");
    if (!repo.getConfig().isRegistered()) throw VcsException("user is not registered, run: git register");
    if (repo.isHeadDetached()) throw VcsException("cannot commit in detached HEAD");
    if (repo.isMerging()) throw VcsException("merge in progress, resolve conflicts first");
    if (repo.getStaging().isEmpty()) throw VcsException("nothing to commit");
}
string CommitService::commit(const string& message) {


    if (!storage.repositoryExists())
        throw VcsException("repository does not exist");

    if (!repo.getConfig().isRegistered())
        throw VcsException("user is not registered, run: git register");

    if (repo.isHeadDetached())
        throw VcsException("cannot commit in detached HEAD");

    if (repo.isMerging())
        throw VcsException("merge in progress, resolve conflicts first");

    if (message.empty())
        throw VcsException("commit message must not be empty");

    if (repo.getStaging().isEmpty())
        throw VcsException("nothing to commit");



    return createStagedCommit(message);
}

string CommitService::createStagedCommit(const string& message) {
    string parentId = repo.getCurrentCommitId();

    Commit* parent = parentId.empty()
        ? NULL
        : repo.getCommits().search(parentId);

    if (!parentId.empty() && parent == NULL)
        throw VcsException("parent commit not found: " + parentId);

    MyArrayList<StagedFile> staged;
    MyArrayList<string> stagedKeys;

    repo.getStaging().getAll(stagedKeys, staged);

    MyArrayList<TrackedFile> files;

    addUnchangedFiles(parent, parentId, files);
    collectStagedFiles(staged, files);

    string author = getCommitAuthor();
    long long timestamp = getCurrentTimestamp();

    string id = Hasher::hashCommit(
        parentId,
        files,
        author,
        timestamp,
        message
    );

    if (repo.getCommits().search(id) != NULL)
        throw VcsException("commit already exists: " + id);

    Commit newCommit(id, parentId, author, timestamp, message);

    for (int i = 0; i < files.size(); i++) { newCommit.getFiles().insert(files.get(i).getRelativePath(), files.get(i)); }

    storeStagedFiles(id, staged);
    repo.recordUndo(repo.getCurrentBranchName(), parentId);




    repo.addCommit(newCommit, repo.getCurrentBranchName());



    repo.getStaging().clear();
    storage.clearStagedFiles();

    storage.save(repo);

    return id;
}