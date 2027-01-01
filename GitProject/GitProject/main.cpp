#include <iostream>
#include <string>

#include "view/CLI.h"
#include "view/ConsoleView.h"

#include "core/Repository.h"

#include "storage/RepositoryStorage.h"
#include "storage/FileManager.h"

#include "service/RepositoryService.h"
#include "service/WorkspaceService.h"
#include "service/FileService.h"
#include "service/CommitService.h"
#include "service/HistoryService.h"
#include "service/BranchService.h"
#include "service/MergeService.h"
#include "service/RemoteService.h"
#include "service/PullRequestService.h"
#include "service/BlockService.h"
#include "service/DiffService.h"
#include "../GitProject/algorithms/FastCDC.h"
#include "algorithms/HashComparator.h"
#include "algorithms/LineMatcher.h"
#include "../GitProject/algorithms/DiffEngine.h"

#include "service/ResetService.h"

#include "service/AssistantService.h"
#include "service/GroqClient.h"
#include "service/HttpClient.h"



using namespace std;

int main() {
    HttpClient::useUtf8Console();

    Repository repository;

    FileManager storage(".");

    if (storage.repositoryExists()) {
        storage.load(repository);
    }

    WorkspaceService workspaceService(repository, storage);
    FileService fileService(storage);

    CommitService commitService(repository, storage);
    RepositoryService repositoryService(repository, storage);
    HistoryService historyService(repository);
    historyService.buildIndex();
    repository.addChangeListener(&historyService);

    BranchService branchService(
        repository,
        storage,
        workspaceService
    );

    LineMatcher lineMatcher;
    DiffEngine diffEngine(lineMatcher);

    MergeService mergeService(
        repository,
        storage,
        workspaceService,
        commitService,
        diffEngine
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

    FastCDC chunker;
    HashComparator chunkComparator;
    BlockService blockService(
        repository,
        storage,
        workspaceService,
        chunker,
        chunkComparator
    );

    ResetService resetService(repository, storage, workspaceService);

    HttpClient httpClient;
    GroqClient chatClient(httpClient);
    AssistantService assistantService(repository, storage, commitService, chatClient);


    DiffService diffService(
        repository,
        storage,
        workspaceService,
        diffEngine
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
        view,
        fileService,
        blockService,
        diffService,
        resetService,
        assistantService


    );

    string input;

    cout << "===================================" << endl;
    cout << "          Git CLI Tester           " << endl;
    cout << "===================================" << endl;

    cout << "Workspace commands:" << endl;
    cout << "touch, write, cat, mkdir, cd, ls, rm, tree" << endl;

    cout << "\nRepository commands:" << endl;
    cout << "init, register, remote, add, commit [-m | --auto], status, explain" << endl;


    cout << "\nHistory commands:" << endl;
    cout << "log, show, search, search --prefix, reset, diff, blocks" << endl;



    cout << "\nBranch and Merge commands:" << endl;
    cout << "branch, checkout, merge, conflict, revert" << endl;

    cout << "\nRemote commands:" << endl;
    cout << "clone, push, pull" << endl;

    cout << "\nPull Request commands:" << endl;
    cout << "pull-request create/list/show/merge/reject" << endl;

    cout << "\nEnter exit to close the program." << endl;

    while (true) {

        cout << "\ngit> ";

        getline(cin, input);

        if (input == "exit")
            break;

        cli.processCommand(input);
    }

    return 0;
}
