#ifndef CLI_H
#define CLI_H

#include <string>
#include <sstream>

#include "ConsoleView.h"
#include "../service/RepositoryService.h"
#include "../service/WorkspaceService.h"
#include "../service/CommitService.h"
#include "../service/HistoryService.h"
#include "../service/BranchService.h"
#include "../service/MergeService.h"
#include "../service/RemoteService.h"
#include "../service/PullRequestService.h"
#include "../service/FileService.h"
#include "../service/BlockService.h"
#include "../service/DiffService.h"
#include "../service/ResetService.h"
#include "../service/AssistantService.h"



using namespace std;

class CLI {
private:
    RepositoryService& repositoryService;
    WorkspaceService& workspaceService;
    CommitService& commitService;
    HistoryService& historyService;
    BranchService& branchService;
    MergeService& mergeService;
    RemoteService& remoteService;
    PullRequestService& pullRequestService;
    ConsoleView& view;
    FileService& fileService;
    BlockService& blockService;
    DiffService& diffService;
    ResetService& resetService;
    AssistantService& assistantService;
    string lastFailedCommand;
    string lastFailedError;


    void runCommand(const string& input);
    void handleAutoCommit();
    void handleExplain(istringstream& arguments);

    bool hasExtraArgument(istringstream& arguments);
    bool readNumber(istringstream& arguments, int& number);

    bool handleRepositoryCommands(const string& command, istringstream& arguments);
    void handleInit(istringstream& arguments);
    void handleRegister(istringstream& arguments);
    void handleRemote(istringstream& arguments);

    bool handleWorkspaceCommands(const string& command, istringstream& arguments);
    void handleAdd(istringstream& arguments);
    void handleRemove(istringstream& arguments);
    void handleListFiles(istringstream& arguments);
    void handleStatus(istringstream& arguments);
    void handleRestore(istringstream& arguments);
    void handleCommit(istringstream& arguments);
    void handleBlocks(istringstream& arguments);
    void handleDiff(istringstream& arguments);

    bool handleHistoryCommands(const string& command, istringstream& arguments);
    void handleLog(istringstream& arguments);
    void handleShow(istringstream& arguments);
    void handleSearch(istringstream& arguments);

    void handleReset(istringstream& arguments);


    bool handleBranchCommands(const string& command, istringstream& arguments);
    void handleBranch(istringstream& arguments);
    void handleCheckout(istringstream& arguments);

    bool handleMergeCommands(const string& command, istringstream& arguments);
    void handleMerge(istringstream& arguments);
    void handleConflict(istringstream& arguments);
    void handleRevert(istringstream& arguments);

    bool handleRemoteCommands(const string& command, istringstream& arguments);
    void handleClone(istringstream& arguments);
    void handlePush(istringstream& arguments);
    void handlePull(istringstream& arguments);

    bool handlePullRequestCommands(const string& command, istringstream& arguments);
    void handlePullRequestCreate(istringstream& arguments);
    void handlePullRequestList(istringstream& arguments);
    void handlePullRequestShow(istringstream& arguments);
    void handlePullRequestMerge(istringstream& arguments);
    void handlePullRequestReject(istringstream& arguments);

    bool isFileCommand(const string& command);
    void handleFileCommand(const string& command, istringstream& arguments);
    void handleTouch(istringstream& arguments);
    void handleWrite(istringstream& arguments);
    void handleCat(istringstream& arguments);
    void handleMkdir(istringstream& arguments);
    void handleCd(istringstream& arguments);
    void handleLs(istringstream& arguments);
    void handleRm(istringstream& arguments);
    void handleTree(istringstream& arguments);

public:
    CLI(
        RepositoryService& repositoryService,
        WorkspaceService& workspaceService,
        CommitService& commitService,
        HistoryService& historyService,
        BranchService& branchService,
        MergeService& mergeService,
        RemoteService& remoteService,
        PullRequestService& pullRequestService,
        ConsoleView& view,
        FileService& fileService,
        BlockService& blockService,
        DiffService& diffService,
        ResetService& resetService,
        AssistantService& assistantService

    );

    string getPrompt();
    void processCommand(const string& input);
};

#endif
