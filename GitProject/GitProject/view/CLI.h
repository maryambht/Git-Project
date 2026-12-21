#ifndef CLI_H
#define CLI_H

#include <string>
#include <sstream>

#include "ConsoleView.h"
#include "../service/RepositoryService.h"

using namespace std;

class CLI {
private:
    RepositoryService& repositoryService;
    ConsoleView& view;

    void handleRepositoryCommands(
        const string& command,
        istringstream& arguments
    );

    void handleInit(istringstream& arguments);
    void handleRegister(istringstream& arguments);
    void handleRemote(istringstream& arguments);

public:
    CLI(RepositoryService& repositoryService, ConsoleView& view);

    void processCommand(const string& input);
};

#endif