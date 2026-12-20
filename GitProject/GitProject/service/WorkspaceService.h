#ifndef WORKSPACE_SERVICE_H
#define WORKSPACE_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../datastructers/MyArrayList.h"
#include "../storage/IRepositoryStorage.h"
using namespace std;

struct StatusReport {
    bool detached;
    bool merging;
    string headCommitId;
    string currentBranch;
    MyArrayList<StagedFile> staged;
    MyArrayList<string> modified;
    MyArrayList<string> deleted;
    MyArrayList<string> untracked;

    StatusReport() : detached(false), merging(false) {}
};

class WorkspaceService {
private:
    Repository& repo;
    IRepositoryStorage& storage;

    Commit* headCommit();
    TrackedFile* findInHead(const string& path);
    bool matchesPath(const string& target, const string& filePath);
    void writeCommitFiles(const string& commitId, Commit* commit);

public:
    WorkspaceService(Repository& repo, IRepositoryStorage& storage);

    void checkRepositoryExists();

    void add(const string& path);
    void remove(const string& path);
    void listFiles(MyArrayList<string>& result);
    void restore(const string& path, bool stagedOnly);

    void status(StatusReport& report);
    bool isClean();
    void checkCleanState();

    string readCommitContent(const string& commitId, const string& path);
    void checkoutFiles(const string& fromCommitId, const string& toCommitId);
    void restoreWorkingTree(const string& commitId);
};

#endif