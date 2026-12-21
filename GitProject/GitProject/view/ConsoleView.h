#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

class ConsoleView {
public:
    void showInitResult(bool success);
    void showUnknownCommand();

    void showRegisterResult(bool success);
    void showInvalidArguments();

    void showRemoteResult(bool success);
};

#endif