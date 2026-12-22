#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

#include <string>
#include "../service/WorkspaceService.h"
#include "../core/Commit.h"
#include "../core/PullRequest.h"

using namespace std;

class ConsoleView {
private:
    string formatTimestamp(long long milliseconds);

public:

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

    
};

#endif