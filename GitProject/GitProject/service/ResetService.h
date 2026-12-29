#ifndef RESET_SERVICE_H
#define RESET_SERVICE_H
#include <string>
#include "../core/Repository.h"
#include "../storage/RepositoryStorage.h"
#include "WorkspaceService.h"
using namespace std;
enum ResetMode { RESET_SOFT, RESET_MIXED, RESET_HARD };
class ResetService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;
    Commit* findCommit(const string& idOrPrefix);
    bool isInParentChain(const string& startId, const string& wantedId);
    void checkCondition(const string& targetTip, bool targetMustBeAncestor, const string& currentTip);
    void refreshStaging(Commit* head);

    void rebuildBranch(const string& branchName, const string& targetTip);
public:
    ResetService(Repository& repo, RepositoryStorage& storage, WorkspaceService& workspace);
    string reset(ResetMode mode, const string& target);
    string undo(string& branchOut);
};
#endif
