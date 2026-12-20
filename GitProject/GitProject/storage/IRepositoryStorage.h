#ifndef IREPOSITORY_STORAGE_H
#define IREPOSITORY_STORAGE_H

#include "../core/Repository.h"

class IRepositoryStorage {
public:
    virtual ~IRepositoryStorage() {}

    virtual bool repositoryExists() = 0;

    virtual void createLayout() = 0;

    virtual void save(Repository& repository) = 0;

    virtual void load(Repository& repository) = 0;

    virtual string readCommitFile(const string& commitId,const string& path) = 0;

    virtual void listWorkingFiles(MyArrayList<string>& files) = 0;

    virtual string readWorkingFile(const string& path) = 0;

    virtual void writeWorkingFile(const string& path,
        const string& content) = 0;

    virtual void deleteWorkingFile(const string& path) = 0;

    virtual bool workingFileExists(const string& path) = 0;

    virtual void writeStagedFile(const string& path, const string& content) = 0;
    virtual string readStagedFile(const string& path) = 0;
    virtual void clearStagedFiles() = 0;

};

#endif