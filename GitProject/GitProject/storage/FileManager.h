#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include "RepositoryStorage.h"
using namespace std;

class FileManager : public RepositoryStorage {
private:
    string rootPath;

public:
    FileManager(const string& rootPath = ".");

    bool repositoryExists() override;
    void createLayout() override;
    void load(Repository& repo) override;
    void save(Repository& repo) override;

    void listWorkingFiles(MyArrayList<string>& paths) override;
    bool workingFileExists(const string& path) override;
    string readWorkingFile(const string& path) override;
    void writeWorkingFile(const string& path, const string& content) override;
    void deleteWorkingFile(const string& path) override;

    void writeStagedFile(const string& path, const string& content) override;
    string readStagedFile(const string& path) override;
    void clearStagedFiles() override;

    void writeCommitFile(const string& commitId, const string& path, const string& content) override;
    string readCommitFile(const string& commitId, const string& path) override;

    bool remoteExists(const string& remotePath) override;
    void createRemoteLayout(const string& remotePath) override;
    void loadRemote(const string& remotePath, Repository& remoteRepo) override;
    void saveRemote(const string& remotePath, Repository& remoteRepo) override;
    void copyCommitToRemote(const string& remotePath, const string& commitId) override;
    void copyCommitFromRemote(const string& remotePath, const string& commitId) override;
    void copyRepository(const string& fromPath, const string& toPath) override;

    void deleteStagedFile(const string& path);
    bool isDirectoryEmptyOrMissing(const string& path) override;


    void listWorkingDirectories(MyArrayList<string>& paths) override;
    bool workingDirectoryExists(const string& path) override;
    void createWorkingDirectory(const string& path) override;
    void deleteWorkingDirectory(const string& path) override;
    void onlydeleteWorkingFile(const string& path) override;
};

#endif