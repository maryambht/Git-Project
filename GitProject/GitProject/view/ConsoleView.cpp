#include "ConsoleView.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <iostream>

using namespace std;

void ConsoleView::showInitResult(bool success) {
    if (success) {
        cout << "Initialized empty repository successfully." << endl;
    }
    else {
        cout << "Repository already exists." << endl;
    }
}

void ConsoleView::showUnknownCommand() {
    lastError = "Unknown command.";

    cout << "Unknown command." << endl;
}

void ConsoleView::showRemoteResult(bool success) {
    if (success) {
        cout << "Remote repository configured successfully." << endl;
    }
    else {
        cout << "Failed to configure remote repository." << endl;
    }
}

void ConsoleView::showRegisterResult(bool success) {
    if (success) {
        cout << "User registered successfully." << endl;
    }
    else {
        cout << "Could not register user. Make sure the repository is initialized and the information is valid." << endl;
    }
}

void ConsoleView::showInvalidArguments() {
    lastError = "Invalid arguments.";

    cout << "Invalid arguments." << endl;
}

void ConsoleView::showError(const string& message) {
    lastError = message;

    cout << "Error: " << message << endl;
}



void ConsoleView::showAddResult(const string& path) {
    cout << "File added successfully: " << path << endl;
}

void ConsoleView::showRemoveResult(const string& path) {
    cout << "File removed successfully: " << path << endl;
}



void ConsoleView::showFileList(MyArrayList<string>& files) {
    if (files.isEmpty()) {
        cout << "No tracked files." << endl;
        return;
    }

    cout << "Tracked files:" << endl;

    for (int i = 0; i < files.size(); i++) {
        cout << "  " << files.get(i) << endl;
    }
}

void ConsoleView::showStatus(StatusReport& report) {

    cout << "Repository status:" << endl;

    if (report.detached) {
        cout << "HEAD detached at " << report.headCommitId << endl;
    }
    else {
        cout << "On branch: " << report.currentBranch << endl;
    }

    if (report.merging) {
        cout << "Merge in progress." << endl;
    }

    cout << endl;

    cout << "Changes to be committed:" << endl;

    if (report.staged.isEmpty()) {
        cout << "  No staged changes." << endl;
    }
    else {
        for (int i = 0; i < report.staged.size(); i++) {

            StagedFile& file = report.staged.get(i);

            cout << "  ";

            if (file.isAdded()) {
                cout << "Added: ";
            }
            else if (file.isModified()) {
                cout << "Modified: ";
            }
            else if (file.isDeleted()) {
                cout << "Deleted: ";
            }

            cout << file.getRelativePath() << endl;
        }
    }

    cout << endl;

    cout << "Changes not staged for commit:" << endl;

    if (report.modified.isEmpty() && report.deleted.isEmpty()) {
        cout << "  No unstaged changes." << endl;
    }
    else {
        for (int i = 0; i < report.modified.size(); i++) {
            cout << "  Modified: "
                << report.modified.get(i) << endl;
        }

        for (int i = 0; i < report.deleted.size(); i++) {
            cout << "  Deleted: "
                << report.deleted.get(i) << endl;
        }
    }

    cout << endl;

    cout << "Untracked files:" << endl;

    if (report.untracked.isEmpty()) {
        cout << "  No untracked files." << endl;
    }
    else {
        for (int i = 0; i < report.untracked.size(); i++) {
            cout << "  " << report.untracked.get(i) << endl;
        }
    }
}

void ConsoleView::showRestoreResult(
    const string& path,
    bool stagedOnly
) {
    if (stagedOnly) {
        cout << "Staged changes discarded: " << path << endl;
    }
    else {
        cout << "File restored successfully: " << path << endl;
    }
}

void ConsoleView::showCommitResult(
    const string& commitId,
    const string& message
) {
    cout << "Commit created successfully." << endl;
    cout << "Commit ID: " << commitId << endl;
    cout << "Message: " << message << endl;
}
void ConsoleView::showLog(MyArrayList<Commit*>& commits) {
    if (commits.isEmpty()) {
        cout << "No commits yet." << endl;
        return;
    }

    for (int i = 0; i < commits.size(); i++) {
        Commit* commit = commits.get(i);

        cout << "commit " << commit->getCommitHash() << endl;
        cout << "Author: " << commit->getAuthor() << endl;
        cout << "Date:   " << formatTimestamp(commit->getTimestamp()) << endl;
        cout << endl << "    " << commit->getMessage() << endl;

        if (i < commits.size() - 1)
            cout << endl;
    }
}

void ConsoleView::showCommitDetails(Commit* commit) {
    cout << "commit " << commit->getCommitHash() << endl;

    if (commit->isRoot())
        cout << "Parent: (none, root commit)" << endl;
    else
        cout << "Parent: " << commit->getParentHash() << endl;

    cout << "Author: " << commit->getAuthor() << endl;
    cout << "Date:   " << formatTimestamp(commit->getTimestamp()) << endl;
    cout << endl << "    " << commit->getMessage() << endl;

    MyArrayList<string> paths;
    MyArrayList<TrackedFile> files;
    commit->getFiles().inorder(paths, files);

    cout << endl << "Files in this commit (" << paths.size() << "):" << endl;

    for (int i = 0; i < paths.size(); i++)
        cout << "    " << paths.get(i) << endl;
}
void ConsoleView::showPrefixSearchResults(const string& prefix, MyArrayList<string>& branches, MyArrayList<Commit*>& commits) {
    cout << "Branches starting with \"" << prefix << "\":" << endl;
    if (branches.isEmpty()) cout << "    (none)" << endl;
    for (int i = 0; i < branches.size(); i++)
        cout << "    " << branches.get(i) << endl;

    cout << "Commits with a word starting with \"" << prefix << "\":" << endl;
    if (commits.isEmpty()) cout << "    (none)" << endl;
    for (int i = 0; i < commits.size(); i++) {
        Commit* commit = commits.get(i);
        cout << "    " << commit->getCommitHash().substr(0, 7)
            << "  " << commit->getMessage() << endl;
    }
}

void ConsoleView::showSearchResults(const string& keyword, MyArrayList<Commit*>& commits) {
    if (commits.isEmpty()) {
        cout << "No commits found for \"" << keyword << "\"." << endl;
        return;
    }

    cout << commits.size() << " commit(s) found for \"" << keyword << "\":" << endl;

    for (int i = 0; i < commits.size(); i++) {
        Commit* commit = commits.get(i);

        cout << "    " << commit->getCommitHash().substr(0, 7)
            << "  " << commit->getMessage() << endl;
    }
}
string ConsoleView::formatTimestamp(long long milliseconds) {

    time_t seconds = milliseconds / 1000;

    tm timeInfo;

    if (localtime_s(&timeInfo, &seconds) != 0)
        return "Invalid timestamp";

    stringstream result;

    result << put_time(&timeInfo, "%Y-%m-%d %H:%M:%S");

    return result.str();
}

void ConsoleView::showBranchList(MyArrayList<string>& lines) {
    if (lines.isEmpty()) {
        cout << "No branches." << endl;
        return;
    }

    for (int i = 0; i < lines.size(); i++)
        cout << lines.get(i) << endl;
}

void ConsoleView::showBranchCreated(const string& name) {
    cout << "Branch created: " << name << endl;
}

void ConsoleView::showCheckoutBranch(const string& name) {
    cout << "Switched to branch '" << name << "'" << endl;
}

void ConsoleView::showCheckoutCommit(const string& commitId) {
    cout << "Note: HEAD is now detached at " << commitId.substr(0, 7) << endl;
}

void ConsoleView::showMergeSuccess(const string& source) {
    cout << "Merged branch '" << source << "' successfully." << endl;
}

void ConsoleView::showMergeUpToDate() {
    cout << "Already up to date." << endl;
}

void ConsoleView::showMergeConflicts(MyArrayList<string>& paths) {
    cout << "Automatic merge failed. Conflicts found in " << paths.size() << " file(s):" << endl;

    for (int i = 0; i < paths.size(); i++)
        cout << "    " << paths.get(i) << endl;

    cout << "Resolve them with: git conflict resolve <file_path> --use <ours | theirs | manual>" << endl;
    cout << "Or cancel the merge with: git merge --abort" << endl;
}

void ConsoleView::showMergeAborted() {
    cout << "Merge aborted." << endl;
}

void ConsoleView::showResolveResult(const string& path, bool mergeCompleted) {
    cout << "Conflict resolved: " << path << endl;

    if (mergeCompleted)
        cout << "All conflicts resolved. Merge commit created." << endl;
}

void ConsoleView::showRevertResult(const string& commitId) {
    cout << "Reverted. New commit: " << commitId.substr(0, 7) << endl;
}

void ConsoleView::showCloneResult(const string& remotePath, const string& localPath) {
    cout << "Cloned '" << remotePath << "' into '" << localPath << "'." << endl;
}

void ConsoleView::showPushResult(const string& branchName) {
    cout << "Pushed branch '" << branchName << "' to the remote repository." << endl;
}

void ConsoleView::showPullResult(const string& branchName) {
    cout << "Pulled branch '" << branchName << "' from the remote repository." << endl;
}

void ConsoleView::showPullRequestCreated(int id) {
    cout << "Pull request #" << id << " created." << endl;
}

void ConsoleView::showPullRequestList(MyArrayList<PullRequest>& requests) {
    if (requests.isEmpty()) {
        cout << "No pull requests." << endl;
        return;
    }

    for (int i = 0; i < requests.size(); i++) {
        PullRequest& request = requests.get(i);

        cout << "#" << request.getId() << "  [" << request.getStatus() << "]  "
            << request.getSourceBranch() << " -> " << request.getTargetBranch()
            << "  " << request.getTitle() << endl;
    }
}

void ConsoleView::showPullRequestDetails(PullRequest* request) {
    cout << "Pull request #" << request->getId() << endl;
    cout << "Title:  " << request->getTitle() << endl;
    cout << "Source: " << request->getSourceBranch() << endl;
    cout << "Target: " << request->getTargetBranch() << endl;
    cout << "Status: " << request->getStatus() << endl;
}

void ConsoleView::showPullRequestMerged(int id, bool alreadyUpToDate) {
    if (alreadyUpToDate)
        cout << "Pull request #" << id << " marked as merged (branches were already up to date)." << endl;
    else
        cout << "Pull request #" << id << " merged successfully." << endl;
}

void ConsoleView::showPullRequestRejected(int id) {
    cout << "Pull request #" << id << " rejected." << endl;
}





void ConsoleView::showTouchResult(const string& path, bool created) {
    if (created)
        cout << "File created: " << path << endl;
    else
        cout << "File already exists: " << path << endl;
}

void ConsoleView::showWriteResult(const string& path, bool append) {
    if (append)
        cout << "Text appended to: " << path << endl;
    else
        cout << "File written: " << path << endl;
}

void ConsoleView::showFileContent(const string& content) {
    cout << content;

    if (!content.empty() && content[content.size() - 1] != '\n')
        cout << endl;
}

void ConsoleView::showMkdirResult(const string& path) {
    cout << "Directory created: " << path << endl;
}

void ConsoleView::showDeleteResult(const string& path, bool isDirectory) {
    cout << (isDirectory ? "Directory removed: " : "File removed: ") << path << endl;
}

void ConsoleView::displayTree(MyArrayList<string>& lines) {
    for (int i = 0; i < lines.size(); i++)
        cout << lines.get(i) << endl;
}


void ConsoleView::showBlocks(const string& path, MyArrayList<Chunk>& chunks, int removed) {
    cout << "Blocks of " << path << ":" << endl;

    int changedCount = 0;

    for (int i = 0; i < chunks.size(); i++) {
        Chunk& chunk = chunks.get(i);

        cout << "  block " << i
            << "  [" << chunk.getStart() << ", " << chunk.getEnd() << ")"
            << "  size=" << chunk.getSize()
            << "  " << chunk.getHash();

        if (chunk.isChanged()) {
            cout << "  CHANGED";
            changedCount++;
        }
        cout << endl;
    }

    cout << "Total: " << chunks.size() << " blocks, "
        << changedCount << " changed" << endl;

    if (removed > 0)
        cout << removed << " block(s) of the last commit are no longer present" << endl;
}

static string withoutBom(const string& text) {
    if (text.compare(0, 3, "\xEF\xBB\xBF") == 0)
        return text.substr(3);

    return text;
}


void ConsoleView::showDiff(MyArrayList<FileChange>& changes) {
    if (changes.size() == 0) {
        cout << "No changes" << endl;
        return;
    }

    for (int i = 0; i < changes.size(); i++) {
        FileChange& change = changes.get(i);
        ChangeType::Type type = change.getChangeType().getType();

        cout << (type == ChangeType::ADDED ? "ADDED"
            : type == ChangeType::DELETED ? "DELETED" : "MODIFIED")
            << ": " << change.getPath() << endl;

        MyArrayList<LineChange>& lines = change.getLines();

        for (int j = 0; j < lines.size(); j++) {
            LineChange& line = lines.get(j);

            cout << (line.getType() == LineChange::ADDED ? '+'
                : line.getType() == LineChange::REMOVED ? '-' : ' ')
                << withoutBom(line.getText()) << endl;


            if (line.isMissingNewline())
                cout << "\\ No newline at end of file" << endl;
        }
    }
}
void ConsoleView::showResetResult(const string& mode, const string& branchName, const string& targetId) {
    cout << "HEAD is now at " << targetId.substr(0, 7) << " (" << mode << ")" << (branchName.empty() ? "" : " on branch " + branchName) << endl;
}
void ConsoleView::showUndoResult(const string& branchName, const string& targetId) {
    cout << "Undo done: " << branchName << " is now at " << targetId.substr(0, 7) << endl;
}
void ConsoleView::clearError() { lastError.clear(); }
const string& ConsoleView::getError() const { return lastError; }
void ConsoleView::showMessage(const string& text) { cout << text << endl; }



