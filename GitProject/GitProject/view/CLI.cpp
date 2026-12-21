#include "CLI.h"
#include <iomanip>

CLI::CLI(RepositoryService& repositoryService, ConsoleView& view)
    : repositoryService(repositoryService), view(view) {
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

    handleRepositoryCommands(command, commandLine);
}

void CLI::handleRepositoryCommands( const string& command,istringstream& arguments) {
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
        view.showUnknownCommand();
    }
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

    if (!(arguments >> name >> email)) {
        view.showInvalidArguments();
        return;
    }

    if (arguments >> extraArgument) {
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