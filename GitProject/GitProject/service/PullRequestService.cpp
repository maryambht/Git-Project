#include "PullRequestService.h"
#include "../exception/VcsException.h"

PullRequestService::PullRequestService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace,
    MergeService& mergeService
) : repo(repo), storage(storage), workspace(workspace), mergeService(mergeService) {
}

PullRequest* PullRequestService::findRequest(int id) {
    for (int i = 0; i < repo.getPullRequests().size(); i++) {
        if (repo.getPullRequests().get(i).getId() == id)
            return &repo.getPullRequests().get(i);
    }

    return NULL;
}

PullRequest* PullRequestService::getRequest(int id) {
    workspace.checkRepositoryExists();

    PullRequest* request = findRequest(id);

    if (request == NULL)
        throw VcsException("pull request not found: #" + to_string(id));

    return request;
}

int PullRequestService::create(
    const string& source,
    const string& target,
    const string& title
) {
    workspace.checkRepositoryExists();

    if (title.empty())
        throw VcsException("pull request title must not be empty");

    if (!repo.getRefTable().hasBranch(source))
        throw VcsException("branch not found: " + source);

    if (!repo.getRefTable().hasBranch(target))
        throw VcsException("branch not found: " + target);

    if (source == target)
        throw VcsException("source and target branch must be different");

    if (repo.getRefTable().getBranchCommitId(source).empty())
        throw VcsException("branch has no commits: " + source);

    for (int i = 0; i < repo.getPullRequests().size(); i++) {
        PullRequest& request = repo.getPullRequests().get(i);

        if (request.isOpen() &&
            request.getSourceBranch() == source &&
            request.getTargetBranch() == target)
            throw VcsException("an open pull request already exists: #" + to_string(request.getId()));
    }

    int id = repo.getPullRequests().size() + 1;

    repo.getPullRequests().add(PullRequest(id, title, source, target));

    storage.save(repo);

    return id;
}

void PullRequestService::list(MyArrayList<PullRequest>& result) {
    workspace.checkRepositoryExists();

    result.clear();

    for (int i = 0; i < repo.getPullRequests().size(); i++)
        result.add(repo.getPullRequests().get(i));
}

MergeService::MergeResult PullRequestService::merge(int id) {
    PullRequest* request = getRequest(id);

    if (!request->isOpen())
        throw VcsException("pull request #" + to_string(id) + " is not open (" + request->getStatus() + ")");

    string source = request->getSourceBranch();
    string target = request->getTargetBranch();

    if (repo.isHeadDetached() || repo.getCurrentBranchName() != target)
        throw VcsException("checkout the target branch first: git checkout " + target);

    MyArrayList<string> conflictPaths;

    MergeService::MergeResult result = mergeService.merge(source, conflictPaths);

    if (result == MergeService::CONFLICTS) {
        mergeService.abort();

        string paths = "";

        for (int i = 0; i < conflictPaths.size(); i++) {
            if (i > 0)
                paths += ", ";
            paths += conflictPaths.get(i);
        }

        throw VcsException("pull request #" + to_string(id) + " has conflicts in: " + paths
            + ". It was not merged, merge the branches manually with: git merge " + source);
    }

    request->setStatus("MERGED");
    storage.save(repo);

    return result;
}

void PullRequestService::reject(int id) {
    PullRequest* request = getRequest(id);

    if (!request->isOpen())
        throw VcsException("pull request #" + to_string(id) + " is not open (" + request->getStatus() + ")");

    request->setStatus("REJECTED");
    storage.save(repo);
}
