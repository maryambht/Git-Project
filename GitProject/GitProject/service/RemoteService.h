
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

public:
    RemoteService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace
    );

    void createRemote(const string& path);
    void removeRemote();

    void push();
    void pull();
};

#endif
