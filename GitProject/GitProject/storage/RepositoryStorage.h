#ifndef REPOSITORY_STORAGE_H
#define REPOSITORY_STORAGE_H

#include <string>
#include "../core/Repository.h"
#include "../datastructers/MyArrayList.h"
using namespace std;

class RepositoryStorage {
public:
    virtual ~RepositoryStorage() {}


    virtual bool repositoryExists() = 0;
    virtual void createLayout() = 0;
    virtual void load(Repository& repo) = 0;
    virtual void save(Repository& repo) = 0;

    virtual void listWorkingFiles(MyArrayList<string>& paths) = 0;
    virtual bool workingFileExists(const string& path) = 0;
    virtual string readWorkingFile(const string& path) = 0;
    virtual void writeWorkingFile(const string& path, const string& content) = 0;
    virtual void deleteWorkingFile(const string& path) = 0;


    virtual void writeStagedFile(const string& path, const string& content) = 0;
    virtual string readStagedFile(const string& path) = 0;
    virtual void clearStagedFiles() = 0;


    virtual void writeCommitFile(const string& commitId, const string& path, const string& content) = 0;
    virtual string readCommitFile(const string& commitId, const string& path) = 0;

    virtual bool remoteExists(const string& remotePath) = 0;
    virtual void createRemoteLayout(const string& remotePath) = 0;
    virtual void loadRemote(const string& remotePath, Repository& remoteRepo) = 0;
    virtual void saveRemote(const string& remotePath, Repository& remoteRepo) = 0;
    virtual void copyCommitToRemote(const string& remotePath, const string& commitId) = 0;
    virtual void copyCommitFromRemote(const string& remotePath, const string& commitId) = 0;
    virtual void copyRepository(const string& fromPath, const string& toPath) = 0;


    virtual bool isDirectoryEmptyOrMissing(const string& path) = 0;
    virtual void deleteStagedFile(const string& path) = 0;

    virtual void listWorkingDirectories(MyArrayList<string>& paths) = 0;
    virtual bool workingDirectoryExists(const string& path) = 0;
    virtual void createWorkingDirectory(const string& path) = 0;
    virtual void deleteWorkingDirectory(const string& path) = 0;
   
    virtual void onlydeleteWorkingFile(const string& path) = 0;
};

#endif