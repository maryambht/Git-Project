#include "CLI.h"
#include <iomanip>
#include "../exception/VcsException.h"

CLI::CLI(RepositoryService& repositoryService,
    WorkspaceService& workspaceService,
    CommitService& commitService,
    HistoryService& historyService,
    BranchService& branchService,
    MergeService& mergeService,
    RemoteService& remoteService,
    PullRequestService& pullRequestService,
    ConsoleView& view)
    : repositoryService(repositoryService),
    workspaceService(workspaceService),
    commitService(commitService),
    historyService(historyService),
    branchService(branchService),
    mergeService(mergeService),
    remoteService(remoteService),
    pullRequestService(pullRequestService),
    view(view) {
}

bool CLI::hasExtraArgument(istringstream& arguments) {
    string extraArgument;
    return (arguments >> extraArgument) ? true : false;
}

bool CLI::readNumber(istringstream& arguments, int& number) {
    string text;

    if (!(arguments >> text) || text.empty() || text.size() > 9)
        return false;

    number = 0;

    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] < '0' || text[i] > '9')
            return false;

        number = number * 10 + (text[i] - '0');
    }

    return true;
}

void CLI::processCommand(const string& input) {
    istringstream commandLine(input);

    string program;
    string command;

    commandLine >> program >> command;

    if (program != "git" || command.empty()) {
        view.showUnknownCommand();
        return;
    }

    try {
        if (handleRepositoryCommands(command, commandLine))
            return;

        if (handleWorkspaceCommands(command, commandLine))
            return;

        if (handleHistoryCommands(command, commandLine))
            return;

        view.showUnknownCommand();
    }
    catch (VcsException& error) {
        view.showError(error.what());
    }
    catch (exception& error) {
        view.showError(error.what());
    }
}

bool CLI::handleRepositoryCommands(
    const string& command,
    istringstream& arguments
) {
    if (command == "init") {
        handleInit(arguments);
    }
    else if (command == "register") {
        handleRegister(arguments);
    }
    else if (command == "remote") {
        handleRemote(arguments);
    }
    else {
        return false;
    }

    return true;
}
void CLI::handleInit(istringstream& arguments) {
    string extraArgument;

    if (arguments >> extraArgument) {
        view.showUnknownCommand();
        return;
    }
    bool result = repositoryService.init();
    view.showInitResult(result);
}
void CLI::handleRegister(istringstream& arguments) {
    string name;
    string email;
    string extraArgument;

    if (!(arguments >> quoted(name) >> email) ||
        (arguments >> extraArgument)) {
        view.showInvalidArguments();
        return;
    }

    bool result = repositoryService.registerUser(name, email);
    view.showRegisterResult(result);
}
void CLI::handleRemote(istringstream& arguments) {
    string path;
    string extraArgument;

    if (!(arguments >> quoted(path)) ||
        (arguments >> extraArgument)) {

        view.showInvalidArguments();
        return;
    }

    bool result = repositoryService.setRemote(path);

    view.showRemoteResult(result);
}




bool CLI::handleWorkspaceCommands(const string& command, istringstream& arguments) {
    if (command == "add") {
        handleAdd(arguments);
    }
    else if (command == "rm") {
        handleRemove(arguments);
    }
    else if (command == "ls-files") {
        handleListFiles(arguments);
    }
    else if (command == "status") {
        handleStatus(arguments);
    }
    else if (command == "restore") {
        handleRestore(arguments);
    }
    else if (command == "commit") {
        handleCommit(arguments);
    }
    else {
        return false;
    }
    return true;
}

void CLI::handleAdd(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.add(path);
    view.showAddResult(path);
}

void CLI::handleRemove(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.remove(path);
    view.showRemoveResult(path);
}

void CLI::handleListFiles(istringstream& arguments) {
    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MyArrayList<string> files;
    workspaceService.listFiles(files);
    view.showFileList(files);
}

void CLI::handleStatus(istringstream& arguments) {
    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    StatusReport report;
    workspaceService.status(report);
    view.showStatus(report);
}

void CLI::handleRestore(istringstream& arguments) {
    string first;
    string path;
    bool stagedOnly = false;

    if (!(arguments >> quoted(first))) {
        view.showInvalidArguments();
        return;
    }

    if (first == "--staged") {
        stagedOnly = true;

        if (!(arguments >> quoted(path))) {
            view.showInvalidArguments();
            return;
        }
    }
    else {
        path = first;
    }

    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.restore(path, stagedOnly);
    view.showRestoreResult(path, stagedOnly);
}

void CLI::handleCommit(istringstream& arguments) {
    string flag;
    string message;

    if (!(arguments >> flag) || flag != "-m" ||
        !(arguments >> quoted(message)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    string commitId = commitService.commit(message);
    view.showCommitResult(commitId, message);
}


bool CLI::handleHistoryCommands(const string& command, istringstream& arguments) {
    if (command == "log") {
        handleLog(arguments);
    }
    else if (command == "show") {
        handleShow(arguments);
    }
    else if (command == "search") {
        handleSearch(arguments);
    }
    else {
        return false;
    }
    return true;
}

void CLI::handleLog(istringstream& arguments) {
    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.checkRepositoryExists();

    MyArrayList<Commit*> commits;
    historyService.getCommitHistory(commits);
    view.showLog(commits);
}

void CLI::handleShow(istringstream& arguments) {
    string commitId;

    if (!(arguments >> commitId) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.checkRepositoryExists();

    string fullId = historyService.resolveCommitId(commitId);
    view.showCommitDetails(historyService.getCommitInfo(fullId));
}

void CLI::handleSearch(istringstream& arguments) {
    string keyword;

    if (!(arguments >> quoted(keyword)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.checkRepositoryExists();

    MyArrayList<Commit*> commits;
    historyService.searchCommits(keyword, commits);
    view.showSearchResults(keyword, commits);
}
