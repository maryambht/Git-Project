#ifndef COMMIT_SERVICE_H
#define COMMIT_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../datastructers/MyArrayList.h"
#include "../storage/RepositoryStorage.h"

using namespace std;

class CommitService {
private:
    Repository& repo;
    RepositoryStorage& storage;

    long long getCurrentTimestamp();
    string getCommitAuthor();

    void addUnchangedFiles(Commit* parent, const string& parentId,MyArrayList<TrackedFile>& files );

    void collectStagedFiles(MyArrayList<StagedFile>& staged, MyArrayList<TrackedFile>& files);

    void storeStagedFiles(const string& commitId,MyArrayList<StagedFile>& staged);

public:
    CommitService(Repository& repo, RepositoryStorage& storage);

    void checkCanCommit();


    string commit(const string& message);
    string createStagedCommit(const string& message);
};

#endif