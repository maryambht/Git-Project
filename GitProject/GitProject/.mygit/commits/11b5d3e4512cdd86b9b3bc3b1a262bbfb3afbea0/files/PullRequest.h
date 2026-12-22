#ifndef PULL_REQUEST_H
#define PULL_REQUEST_H

#include <string>
using namespace std;

class PullRequest {
private:
    int id;
    string title;
    string sourceBranch;
    string targetBranch;
    string status;

public:
    PullRequest();
    PullRequest(int requestId, string requestTitle, string source, string target);
    int getId();
    string getTitle();
    string getSourceBranch();
    string getTargetBranch();
    string getStatus();
    void setStatus(string newStatus);

    bool isOpen();
    
};

#endif