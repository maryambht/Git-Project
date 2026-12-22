#include <iostream>
#include <string>

#include "view/CLI.h"
#include "view/ConsoleView.h"

#include "core/Repository.h"

#include "storage/RepositoryStorage.h"
#include "storage/FileManager.h"

#include "service/RepositoryService.h"
#include "service/WorkspaceService.h"
#include "service/CommitService.h"
#include "service/HistoryService.h"
#include "service/BranchService.h"
#include "service/MergeService.h"
#include "service/RemoteService.h"
#include "service/PullRequestService.h"

using namespace std;

int main() {

    Repository repository;

    FileManager storage(".");

    if (storage.repositoryExists()) {
        storage.load(repository);
    }

    WorkspaceService workspaceService(repository, storage);
    CommitService commitService(repository, storage);
    RepositoryService repositoryService(repository, storage);
    HistoryService historyService(repository);

    BranchService branchService(
        repository,
        storage,
        workspaceService
    );

    MergeService mergeService(
        repository,
        storage,
        workspaceService,
        commitService
    );

    RemoteService remoteService(
        repository,
        storage,
        workspaceService
    );

    PullRequestService pullRequestService(
        repository,
        storage,
        workspaceService,
        mergeService
    );

    ConsoleView view;

    CLI cli(
        repositoryService,
        workspaceService,
        commitService,
        historyService,
        branchService,
        mergeService,
        remoteService,
        pullRequestService,
        view
    );

    string input;

    cout << "===================================" << endl;
    cout << "          Git CLI Tester           " << endl;
    cout << "===================================" << endl;

    cout << "Repository, Workspace, History," << endl;
    cout << "Branch and Merge commands are available." << endl;
    cout << "Enter exit to close the program." << endl;

    while (true) {

        cout << "\ngit> ";

        getline(cin, input);

        if (input == "exit")
            break;

        cli.processCommand(input);
    }

    return 0;
}