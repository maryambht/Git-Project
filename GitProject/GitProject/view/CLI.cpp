#include "CLI.h"
#include <iomanip>
#include "../exception/VcsException.h"
#include <iostream>
#include "../service/ResetService.h"



CLI::CLI(RepositoryService& repositoryService,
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
    AssistantService& assistantService)

    : repositoryService(repositoryService),
    workspaceService(workspaceService),
    commitService(commitService),
    historyService(historyService),
    branchService(branchService),
    mergeService(mergeService),
    remoteService(remoteService),
    pullRequestService(pullRequestService),
    view(view), fileService(fileService), blockService(blockService),
    diffService(diffService),
    resetService(resetService),
    assistantService(assistantService) {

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
    view.clearError();
    runCommand(input);
    istringstream words(input); string program, command; words >> program >> command;
    if (!view.getError().empty() && !(program == "git" && command == "explain")) {
        lastFailedCommand = input; lastFailedError = view.getError();
    }
}
void CLI::runCommand(const string& input) {

    istringstream commandLine(input);

    string program;
    string command;

    commandLine >> program >> command;

    if (isFileCommand(program)) {
        istringstream fileArguments(input);
        fileArguments >> program;

        try {
            fileService.validateCurrentDirectory();
            handleFileCommand(program, fileArguments);
        }
        catch (VcsException& error) {
            view.showError(error.what());
        }
        catch (exception& error) {
            view.showError(error.what());
        }
        return;
    }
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

        if (handleBranchCommands(command, commandLine))
            return;

        if (handleMergeCommands(command, commandLine))
            return;

        if (handleRemoteCommands(command, commandLine))
            return;

        if (handlePullRequestCommands(command, commandLine))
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

    if (!(arguments >> quoted(path, '"', '\0')) || (arguments >> extraArgument)) {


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
    else if (command == "explain") { handleExplain(arguments); }

    else if (command == "blocks") {
        handleBlocks(arguments);
    }
    else if (command == "diff") {
        handleDiff(arguments);
    }

    else {
        return false;
    }
    return true;
}

void CLI::handleAdd(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.add(fileService.resolveForGit(path));

    view.showAddResult(path);
}

void CLI::handleRemove(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.remove(fileService.resolveForGit(path));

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

    if (!(arguments >> quoted(first, '"', '\0'))) {
        view.showInvalidArguments();
        return;
    }

    if (first == "--staged") {
        stagedOnly = true;

        if (!(arguments >> quoted(path, '"', '\0'))) {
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

    workspaceService.restore(fileService.resolveForGit(path), stagedOnly);

    view.showRestoreResult(path, stagedOnly);
}
void CLI::handleAutoCommit() {
    commitService.checkCanCommit();
    string message;
    try { view.showMessage("Requesting commit suggestion from Groq..."); message = assistantService.generateCommitMessage(); }
    catch (exception& e) { view.showError(e.what()); view.showMessage("Fallback: git commit -m \"<message>\""); return; }
    view.showMessage("Suggested message: " + message);
    string answer;
    while (answer != "y" && answer != "e" && answer != "n") {
        view.showMessage("[y] commit, [e] edit, [n] cancel:");
        if (!getline(cin, answer)) { answer = "n"; }
    }
    if (answer == "n") { view.showMessage("Commit cancelled."); return; }
    if (answer == "e") { view.showMessage("New message:"); if (!getline(cin, message)) return; }
    string id = commitService.commit(message); view.showCommitResult(id, message);
}
void CLI::handleExplain(istringstream& arguments) {
    if (hasExtraArgument(arguments)) { view.showInvalidArguments(); return; }
    if (lastFailedCommand.empty()) { view.showMessage("No command has failed since the program started."); return; }
    view.showMessage(assistantService.prepareErrorExplanation(lastFailedCommand, lastFailedError));
}


void CLI::handleCommit(istringstream& arguments) {
    string flag;
    string message;

    if (!(arguments >> flag)) {
        view.showInvalidArguments();
        return;
    }


    if (flag == "--auto" && !hasExtraArgument(arguments)) { handleAutoCommit(); return; }
    if (flag != "-m" || !(arguments >> quoted(message)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    string commitId = commitService.commit(message);
    view.showCommitResult(commitId, message);
}

void CLI::handleBlocks(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MyArrayList<Chunk> chunks;
    int removed = blockService.analyze(fileService.resolveForGit(path), chunks);

    view.showBlocks(path, chunks, removed);
}

void CLI::handleDiff(istringstream& arguments) {
    string argument;
    string path = ".";
    bool staged = false;
    bool hasPath = false;

    while (arguments >> quoted(argument, '"', '\0')) {
        if (argument == "--staged" && !staged && !hasPath) {
            staged = true;
        }
        else if (!hasPath && argument.compare(0, 2, "--") != 0) {
            path = argument;
            hasPath = true;
        }
        else {
            view.showInvalidArguments();
            return;
        }
    }

    MyArrayList<FileChange> changes;

    if (hasPath)
        path = fileService.resolveForGit(path);


    diffService.diff(path, staged, changes);
    view.showDiff(changes);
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
    else if (command == "reset") {
        handleReset(arguments);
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

    arguments >> ws;
    bool isQuoted = arguments.peek() == '"';

    if (!(arguments >> quoted(keyword))) {
        view.showInvalidArguments();
        return;
    }

    if (!isQuoted && keyword == "--prefix") {
        string prefix;
        if (!(arguments >> quoted(prefix)) || hasExtraArgument(arguments)) {
            view.showInvalidArguments();
            return;
        }
        workspaceService.checkRepositoryExists();
        MyArrayList<string> branches;
        MyArrayList<Commit*> matches;
        historyService.prefixSearch(prefix, branches, matches);
        view.showPrefixSearchResults(prefix, branches, matches);
        return;
    }

    if (hasExtraArgument(arguments)) {

        view.showInvalidArguments();
        return;
    }

    workspaceService.checkRepositoryExists();

    MyArrayList<Commit*> commits;
    historyService.simpleSearch(keyword, commits);

    view.showSearchResults(keyword, commits);
}


bool CLI::handleBranchCommands(const string& command, istringstream& arguments) {
    if (command == "branch") {
        handleBranch(arguments);
    }
    else if (command == "checkout") {
        handleCheckout(arguments);
    }
    else {
        return false;
    }
    return true;
}

void CLI::handleBranch(istringstream& arguments) {
    string name;

    if (!(arguments >> name)) {
        MyArrayList<string> lines;
        branchService.listBranches(lines);
        view.showBranchList(lines);
        return;
    }

    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    branchService.createBranch(name);
    view.showBranchCreated(name);
}

void CLI::handleCheckout(istringstream& arguments) {
    string target;

    if (!(arguments >> target) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    if (branchService.hasBranch(target)) {
        branchService.checkoutBranch(target);
        view.showCheckoutBranch(target);
        return;
    }

    string commitId;

    try {
        commitId = historyService.resolveCommitId(target);
    }
    catch (VcsException&) {
        throw VcsException("no such branch or commit: " + target);
    }

    branchService.checkoutBranch(commitId);
    view.showCheckoutCommit(commitId);
}




bool CLI::handleMergeCommands(const string& command, istringstream& arguments) {
    if (command == "merge") {
        handleMerge(arguments);
    }
    else if (command == "conflict") {
        handleConflict(arguments);
    }
    else if (command == "revert") {
        handleRevert(arguments);
    }
    else {
        return false;
    }
    return true;
}

void CLI::handleMerge(istringstream& arguments) {
    string value;

    if (!(arguments >> value) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    if (value == "--abort") {
        mergeService.abort();
        view.showMergeAborted();
        return;
    }

    MyArrayList<string> conflictPaths;
    MergeService::MergeResult result = mergeService.merge(value, conflictPaths);

    if (result == MergeService::MERGED)
        view.showMergeSuccess(value);
    else if (result == MergeService::UP_TO_DATE)
        view.showMergeUpToDate();
    else
        view.showMergeConflicts(conflictPaths);
}

void CLI::handleConflict(istringstream& arguments) {
    string subCommand;
    string path;
    string flag;
    string mode;

    if (!(arguments >> subCommand) || subCommand != "resolve" ||
        !(arguments >> quoted(path, '"', '\0')) ||
        !(arguments >> flag) || flag != "--use" ||
        !(arguments >> mode) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    bool mergeCompleted = mergeService.resolve(fileService.resolveForGit(path), mode);

    view.showResolveResult(path, mergeCompleted);
}

void CLI::handleRevert(istringstream& arguments) {
    string commitId;

    if (!(arguments >> commitId) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    workspaceService.checkRepositoryExists();

    string fullId = historyService.resolveCommitId(commitId);
    string newId = mergeService.revert(fullId);
    view.showRevertResult(newId);
}

bool CLI::handleRemoteCommands(const string& command, istringstream& arguments) {
    if (command == "clone") {
        handleClone(arguments);
    }
    else if (command == "push") {
        handlePush(arguments);
    }
    else if (command == "pull") {
        handlePull(arguments);
    }
    else {
        return false;
    }
    return true;
}

void CLI::handleClone(istringstream& arguments) {
    string remotePath;
    string localPath;

    if (!(arguments >> quoted(remotePath, '"', '\0') >> quoted(localPath, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    remoteService.clone(remotePath, localPath);
    view.showCloneResult(remotePath, localPath);
}

void CLI::handlePush(istringstream& arguments) {
    string branchName;

    if (!(arguments >> branchName) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    remoteService.push(branchName);
    view.showPushResult(branchName);
}

void CLI::handlePull(istringstream& arguments) {
    string branchName;

    if (!(arguments >> branchName) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    remoteService.pull(branchName);
    view.showPullResult(branchName);
}


bool CLI::handlePullRequestCommands(const string& command, istringstream& arguments) {
    if (command != "pull-request")
        return false;

    string subCommand;

    if (!(arguments >> subCommand)) {
        view.showInvalidArguments();
        return true;
    }

    if (subCommand == "create") {
        handlePullRequestCreate(arguments);
    }
    else if (subCommand == "list") {
        handlePullRequestList(arguments);
    }
    else if (subCommand == "show") {
        handlePullRequestShow(arguments);
    }
    else if (subCommand == "merge") {
        handlePullRequestMerge(arguments);
    }
    else if (subCommand == "reject") {
        handlePullRequestReject(arguments);
    }
    else {
        view.showInvalidArguments();
    }
    return true;
}

void CLI::handlePullRequestCreate(istringstream& arguments) {
    string source;
    string target;
    string title;

    if (!(arguments >> source >> target >> quoted(title)) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    int id = pullRequestService.create(source, target, title);
    view.showPullRequestCreated(id);
}

void CLI::handlePullRequestList(istringstream& arguments) {
    if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MyArrayList<PullRequest> requests;
    pullRequestService.list(requests);
    view.showPullRequestList(requests);
}

void CLI::handlePullRequestShow(istringstream& arguments) {
    int id;

    if (!readNumber(arguments, id) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    view.showPullRequestDetails(pullRequestService.getRequest(id));
}

void CLI::handlePullRequestMerge(istringstream& arguments) {
    int id;

    if (!readNumber(arguments, id) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MergeService::MergeResult result = pullRequestService.merge(id);
    view.showPullRequestMerged(id, result == MergeService::UP_TO_DATE);
}

void CLI::handlePullRequestReject(istringstream& arguments) {
    int id;

    if (!readNumber(arguments, id) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    pullRequestService.reject(id);
    view.showPullRequestRejected(id);
}
string CLI::getPrompt() {
    fileService.validateCurrentDirectory();
    return "git:" + fileService.getCurrentDirectory() + "> ";
}

bool CLI::isFileCommand(const string& command) {
    return command == "touch" || command == "write" || command == "cat"
        || command == "mkdir" || command == "cd" || command == "ls"
        || command == "rm" || command == "tree";
}

void CLI::handleFileCommand(const string& command, istringstream& arguments) {
    if (command == "touch")
        handleTouch(arguments);
    else if (command == "write")
        handleWrite(arguments);
    else if (command == "cat")
        handleCat(arguments);
    else if (command == "mkdir")
        handleMkdir(arguments);
    else if (command == "cd")
        handleCd(arguments);
    else if (command == "ls")
        handleLs(arguments);
    else if (command == "rm")
        handleRm(arguments);
    else if (command == "tree")
        handleTree(arguments);
}

void CLI::handleTouch(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    bool created = fileService.touch(path);
    view.showTouchResult(path, created);
}

void CLI::handleWrite(istringstream& arguments) {
    string first;
    string path;
    bool append = false;

    if (!(arguments >> quoted(first, '"', '\0'))) {
        view.showInvalidArguments();
        return;
    }

    if (first == "-a") {
        append = true;

        if (!(arguments >> quoted(path, '"', '\0'))) {
            view.showInvalidArguments();
            return;
        }
    }
    else {
        path = first;
    }

    // the text is everything between the first and the last quotation mark
    string rest;
    getline(arguments, rest);

    size_t begin = rest.find_first_not_of(" \t");
    size_t end = rest.find_last_not_of(" \t\r");

    if (begin == string::npos || end <= begin ||
        rest[begin] != '"' || rest[end] != '"') {
        view.showInvalidArguments();
        return;
    }

    string text = rest.substr(begin + 1, end - begin - 1);

    fileService.write(path, text, append);
    view.showWriteResult(path, append);
}

void CLI::handleCat(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    view.showFileContent(fileService.cat(path));
}

void CLI::handleMkdir(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    fileService.mkdir(path);
    view.showMkdirResult(path);
}

void CLI::handleCd(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')) || hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    fileService.cd(path);
}

void CLI::handleLs(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')))
        path = ".";
    else if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MyArrayList<string> lines;
    fileService.ls(path, lines);

    if (lines.size() == 0)
        view.showMessage("Directory is empty.");
    else
        view.displayTree(lines);
}

void CLI::handleRm(istringstream& arguments) {
    string first;
    string path;
    bool recursive = false;

    if (!(arguments >> quoted(first, '"', '\0'))) {
        view.showInvalidArguments();
        return;
    }

    if (first == "-r") {
        recursive = true;

        if (!(arguments >> quoted(path, '"', '\0'))) {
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

    fileService.remove(path, recursive);
    view.showDeleteResult(path, recursive);
}

void CLI::handleTree(istringstream& arguments) {
    string path;

    if (!(arguments >> quoted(path, '"', '\0')))
        path = ".";
    else if (hasExtraArgument(arguments)) {
        view.showInvalidArguments();
        return;
    }

    MyArrayList<string> lines;
    fileService.tree(path, lines);
    view.displayTree(lines);
}
void CLI::handleReset(istringstream& arguments) {
    string first;
    if (!(arguments >> first)) { view.showInvalidArguments(); return; }
    if (first == "--undo") {
        if (hasExtraArgument(arguments)) { view.showInvalidArguments(); return; }
        cout << "Undo will discard uncommitted changes (--hard). Continue? [y/n] " << flush;
        string ans; if (!std::getline(cin, ans) || (ans != "y" && ans != "Y")) { cout << "Aborted." << endl; return; }
        string branch;
        string restored = resetService.undo(branch);
        view.showUndoResult(branch, restored);
        return;
    }
    ResetMode mode = RESET_MIXED;
    string modeName = "--mixed";
    string target = first;
    if (first == "--soft" || first == "--mixed" || first == "--hard") {
        modeName = first;
        mode = (first == "--soft") ? RESET_SOFT : (first == "--hard") ? RESET_HARD : RESET_MIXED;
        if (!(arguments >> target)) { view.showInvalidArguments(); return; }
    }
    if (hasExtraArgument(arguments)) { view.showInvalidArguments(); return; }
    if (mode == RESET_HARD) {
        cout << "Warning: reset --hard will discard uncommitted changes. Continue? [y/n] " << flush;
        string ans; if (!std::getline(cin, ans) || (ans != "y" && ans != "Y")) { cout << "Aborted." << endl; return; }
    }
    string resolved = resetService.reset(mode, target);
    view.showResetResult(modeName, "", resolved);
}

