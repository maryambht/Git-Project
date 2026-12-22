#include "ConsoleView.h"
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
    cout << "Invalid arguments." << endl;
}