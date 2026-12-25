
#ifndef DIFF_SERVICE_H
#define DIFF_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/FileChange.h"
#include "../storage/RepositoryStorage.h"
#include "../algorithms/DiffEngine.h"
#include "../dataStructers/MyArrayList.h"
#include "WorkspaceService.h"

using namespace std;

class DiffService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;
    DiffEngine& diffEngine;

public:
    DiffService(
        Repository& repo,
        RepositoryStorage& storage,
        WorkspaceService& workspace,
        DiffEngine& diffEngine
    );

    void diff(
        const string& path,
        bool staged,
        MyArrayList<FileChange>& result
    );
};

#endif
