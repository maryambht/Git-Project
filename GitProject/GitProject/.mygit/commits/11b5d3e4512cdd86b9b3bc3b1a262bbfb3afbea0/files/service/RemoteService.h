
#ifndef REMOTE_SERVICE_H
#define REMOTE_SERVICE_H

#include <string>

#include "../core/Repository.h"
#include "../storage/RepositoryStorage.h"
#include "WorkspaceService.h"

using namespace std;

class RemoteService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;

    string getRemotePath();

    bool isAncestor(
        Repository& sourceRepo,
        const string& ancestorId,
        const string& descendantId
    );

    void isRemoteExists(const string& path);

public:
    RemoteService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace
    );

    void push(const string& branchName);

    void pull(const string& branchName);

    void clone(const string& remotePath, const string& localPath);
};

#endif
