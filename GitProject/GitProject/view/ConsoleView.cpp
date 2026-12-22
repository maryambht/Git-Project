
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

void ConsoleView::showError(const string& message) {
    cout << "Error: " << message << endl;
}

// Workspace commands

void ConsoleView::showAddResult(const string& path) {
    cout << "File added successfully: " << path << endl;
}

void ConsoleView::showRemoveResult(const string& path) {
    cout << "File removed successfully: " << path << endl;
}

void ConsoleView::showFileList(MyArrayList<string>& files) {
    if (files.isEmpty()) {
        cout << "No tracked files." << endl;
        return;
    }

    cout << "Tracked files:" << endl;

    for (int i = 0; i < files.size(); i++) {
        cout << "  " << files.get(i) << endl;
    }
}

void ConsoleView::showStatus(StatusReport& report) {

    cout << "Repository status:" << endl;

    if (report.detached) {
        cout << "HEAD detached at " << report.headCommitId << endl;
    }
    else {
        cout << "On branch: " << report.currentBranch << endl;
    }

    if (report.merging) {
        cout << "Merge in progress." << endl;
    }

    cout << endl;

    cout << "Changes to be committed:" << endl;

    if (report.staged.isEmpty()) {
        cout << "  No staged changes." << endl;
    }
    else {
        for (int i = 0; i < report.staged.size(); i++) {

            StagedFile& file = report.staged.get(i);

            cout << "  ";

            if (file.isAdded()) {
                cout << "Added: ";
            }
            else if (file.isModified()) {
                cout << "Modified: ";
            }
            else if (file.isDeleted()) {
                cout << "Deleted: ";
            }

            cout << file.getRelativePath() << endl;
        }
    }

    cout << endl;

    cout << "Changes not staged for commit:" << endl;

    if (report.modified.isEmpty() && report.deleted.isEmpty()) {
        cout << "  No unstaged changes." << endl;
    }
    else {
        for (int i = 0; i < report.modified.size(); i++) {
            cout << "  Modified: "
                << report.modified.get(i) << endl;
        }

        for (int i = 0; i < report.deleted.size(); i++) {
            cout << "  Deleted: "
                << report.deleted.get(i) << endl;
        }
    }

    cout << endl;

    cout << "Untracked files:" << endl;

    if (report.untracked.isEmpty()) {
        cout << "  No untracked files." << endl;
    }
    else {
        for (int i = 0; i < report.untracked.size(); i++) {
            cout << "  " << report.untracked.get(i) << endl;
        }
    }
}

void ConsoleView::showRestoreResult(
    const string& path,
    bool stagedOnly
) {
    if (stagedOnly) {
        cout << "Staged changes discarded: " << path << endl;
    }
    else {
        cout << "File restored successfully: " << path << endl;
    }
}

void ConsoleView::showCommitResult(
    const string& commitId,
    const string& message
) {
    cout << "Commit created successfully." << endl;
    cout << "Commit ID: " << commitId << endl;
    cout << "Message: " << message << endl;
}
