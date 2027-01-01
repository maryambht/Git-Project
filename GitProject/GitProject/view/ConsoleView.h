#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

#include <string>
#include "../dataStructers/MyArrayList.h"
#include "../core/Chunk.h"
#include "../core/FileChange.h"
#include "../service/WorkspaceService.h"
#include "../core/Commit.h"
#include "../core/PullRequest.h"



using namespace std;

class ConsoleView {
private:
    string formatTimestamp(long long milliseconds);
    string lastError;   



public:

    void clearError();
    const string& getError() const;
    void showMessage(const string& text);

    void showUnknownCommand();
    void showInvalidArguments();
    void showError(const string& message);


    void showInitResult(bool success);
    void showRegisterResult(bool success);
    void showRemoteResult(bool success);

    void showAddResult(const string& path);
    void showRemoveResult(const string& path);
    void showFileList(MyArrayList<string>& files);
    void showStatus(StatusReport& report);
    void showRestoreResult(const string& path, bool stagedOnly);
    void showCommitResult(const string& commitId, const string& message);


    void showLog(MyArrayList<Commit*>& commits);
    void showCommitDetails(Commit* commit);
    void showSearchResults(const string& keyword, MyArrayList<Commit*>& commits);
    void showPrefixSearchResults(const string& prefix, MyArrayList<string>& branches, MyArrayList<Commit*>& commits);


    void showResetResult(const string& mode, const string& branchName, const string& targetId);
    void showUndoResult(const string& branchName, const string& targetId);

    void showTouchResult(const string& path, bool created);
    void showWriteResult(const string& path, bool append);
    void showFileContent(const string& content);
    void showMkdirResult(const string& path);
    void showDeleteResult(const string& path, bool isDirectory);
    void displayTree(MyArrayList<string>& lines);

    void showBranchList(MyArrayList<string>& lines);
    void showBranchCreated(const string& name);
    void showCheckoutBranch(const string& name);
    void showCheckoutCommit(const string& commitId);


    void showMergeSuccess(const string& source);
    void showMergeUpToDate();
    void showMergeConflicts(MyArrayList<string>& paths);
    void showMergeAborted();
    void showResolveResult(const string& path, bool mergeCompleted);
    void showRevertResult(const string& commitId);

    void showCloneResult(const string& remotePath, const string& localPath);
    void showPushResult(const string& branchName);
    void showPullResult(const string& branchName);


    void showPullRequestCreated(int id);
    void showPullRequestList(MyArrayList<PullRequest>& requests);
    void showPullRequestDetails(PullRequest* request);
    void showPullRequestMerged(int id, bool alreadyUpToDate);
    void showPullRequestRejected(int id);

    void showBlocks(const string& path, MyArrayList<Chunk>& chunks, int removed);
    void showDiff(MyArrayList<FileChange>& changes);
};

#endif