#include "RepositoryService.h"
#include "../exception/VcsException.h"

RepositoryService::RepositoryService(Repository& repository, RepositoryStorage& repostorage) : repository(repository), repostorage(repostorage) {}

bool RepositoryService::init() {
    if (repostorage.repositoryExists())
        return false;

    repostorage.createLayout();
    repository.setHeadBranch("main");
    repository.getRefTable().setBranchCommitId("main", "");
    repository.sayBranchAdded("main");


    repostorage.save(repository);
    return true;
}

bool RepositoryService::registerUser(const string& name, const string& email) {
    if (!repostorage.repositoryExists())
        return false;

    if (name.empty())
        return false;
    if (email.find('@') == string::npos)
        return false;

    repository.getConfig().registerUser(name, email);

    repostorage.save(repository);

    return true;
}

bool RepositoryService::setRemote(const string& path) {
    if (!repostorage.repositoryExists())
        throw VcsException("repository does not exist, run: git init");
    if (path.empty())
        return false;

    repository.getConfig().setRemote(path);
    repostorage.save(repository);
    return true;
}
