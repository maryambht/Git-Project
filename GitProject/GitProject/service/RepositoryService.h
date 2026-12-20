#ifndef REPOSITORY_SERVICE_H
#define REPOSITORY_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../storage/IRepositoryStorage.h"

using namespace std;
class RepositoryService {
private:
    Repository& repository;
    IRepositoryStorage& repostorage;

public:
    RepositoryService(Repository& repository, IRepositoryStorage& repostorage);
    bool init();
    bool registerUser(const string& name, const string& email);
    bool setRemote(const string& path);
};

#endif
