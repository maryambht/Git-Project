#ifndef REPOSITORY_SERVICE_H
#define REPOSITORY_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../storage/RepositoryStorage.h"

using namespace std;
class RepositoryService {
private:
    Repository& repository;
    RepositoryStorage& repostorage;

public:
    RepositoryService(Repository& repository, RepositoryStorage& repostorage);
    bool init();
    bool registerUser(const string& name, const string& email);
    bool setRemote(const string& path);
};

#endif
