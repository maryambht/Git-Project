#ifndef MERGE_SERVICE_H
#define MERGE_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/MergeState.h"
#include "../core/ChangeType.h"
#include "../dataStructers/MyArrayList.h"
#include "../storage/RepositoryStorage.h"
#include "../algorithms/DiffEngine.h"
#include "WorkspaceService.h"
#include "CommitService.h"

using namespace std;

class MergeService {
public:
    enum MergeResult {
        MERGED,
        CONFLICTS,
        UP_TO_DATE
    };

private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;
    CommitService& commitService;
    DiffEngine& diffEngine;

    Commit* getCommit(const string& commitId);
    string findCommonAncestor(const string& ourId, const string& theirId);
    bool isInHistory(const string& commitId, const string& fromId);

    void handleChange(
        const string& path,
        ChangeType::Type sourceChange,
        const string& baseHash,
        const string& sourceHash,
        Commit* ours,
        const string& theirId,
        MergeState& state
    );

public:
    MergeService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace,
        CommitService& commitService,
        DiffEngine& diffEngine
    );

    MergeResult merge(
        const string& source,
        MyArrayList<string>& conflictPaths
    );

    void abort();
    bool resolve(const string& path, const string& mode);
    string revert(const string& commitId);
};

#endif