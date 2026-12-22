#include "core/PullRequest.h"
#include "exceptions/VcsException.h"

PullRequest::PullRequest() {
    id = 0;
    status = "OPEN";
}

PullRequest::PullRequest(int requestId, string requestTitle, string source, string target) {
    id = requestId;
    title = requestTitle;
    sourceBranch = source;
    targetBranch = target;
    status = "OPEN";
}

int PullRequest::getId() {
    return id;
}

string PullRequest::getTitle() {
    return title;
}

string PullRequest::getSourceBranch() {
    return sourceBranch;
}

string PullRequest::getTargetBranch() {
    return targetBranch;
}

string PullRequest::getStatus() {
    return status;
}

bool PullRequest::isOpen() {
    return status == "OPEN";
}

void PullRequest::setStatus(string newStatus) {
    if (newStatus != "OPEN" && newStatus != "REJECTED" && newStatus != "MERGED")
        throw RepositoryException("invalid request status: " + newStatus);
    status = newStatus;
}