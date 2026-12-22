#ifndef PULL_REQUEST_SERVICE_H
#define PULL_REQUEST_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/PullRequest.h"
#include "../datastructers/MyArrayList.h"
#include "../storage/RepositoryStorage.h"
#include "WorkspaceService.h"
#include "MergeService.h"

using namespace std;

class PullRequestService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;
    MergeService& mergeService;

    PullRequest* findRequest(int id);

public:
    PullRequestService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace,
        MergeService& mergeService
    );

    int create(const string& source, const string& target, const string& title);
    void list(MyArrayList<PullRequest>& result);
    PullRequest* getRequest(int id);

    MergeService::MergeResult merge(int id);
    void reject(int id);
};

#endif
