
#include "BranchService.h"
#include "../exception/VcsException.h"

BranchService::BranchService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace
) : repo(repo), storage(storage), workspace(workspace) {
}

bool BranchService::isValidBranchName(const string& name) {
    if (name.empty())
        return false;

    for (size_t i = 0; i < name.size(); i++) {
        char c = name[i];

        bool valid =
            (c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_';

        if (!valid)
            return false;
    }

    return true;
}

void BranchService::createBranch(const string& name) {
    workspace.checkRepositoryExists();

    if (!repo.hasCommits())
        throw VcsException("No commits yet");

    if (repo.isHeadDetached())
        throw VcsException("Cannot create a branch in detached HEAD");

    if (!isValidBranchName(name))
        throw VcsException("Invalid branch name: " + name);

    if (repo.getRefTable().hasBranch(name))
        throw VcsException("Branch already exists: " + name);

    string tip = repo.getCurrentCommitId();

    repo.getBranchTree().createBranch(
        name,
        repo.getCurrentBranchName(),
        tip
    );

    repo.getRefTable().setBranchCommitId(name, tip);
    repo.sayBranchAdded(name);

    storage.save(repo);
}
void BranchService::generateBranchTree(
    BranchTree::BranchNode* node,
    const string& prefix,
    bool isLast,
    const string& current,
    MyArrayList<string>& lines,
    int& colorIndex
) {
    const char* colors[] = {
        "\033[31m",
        "\033[32m",
        "\033[33m",
        "\033[34m",
        "\033[35m",
        "\033[36m"
    };

    const char* reset = "\033[0m";

    string line = prefix;
    string childPrefix = prefix;

    if (node->parent != NULL) {
        if (isLast) {
            line += "`";
            childPrefix += " ";
        }
        else {
            line += "|";
            childPrefix += "|";
        }

        line += "----------------";
        childPrefix += "                ";
    }

    const char* color = colors[colorIndex % 6];
    colorIndex++;

    line += color;
    line += "o ";
    line += node->name;
    line += reset;

    if (node->parent != NULL && !node->forkCommitId.empty()) {
        line += "  (fork: ";
        line += node->forkCommitId.substr(0, 7);
        line += ")";
    }

    if (node->name == current) {
        line += "  *";
    }

    lines.add(line);

    for (int i = 0; i < node->children.size(); i++) {


        lines.add(childPrefix + "|");

        bool lastChild = false;

        if (i == node->children.size() - 1) {
            lastChild = true;
        }

        generateBranchTree(
            node->children.get(i),
            childPrefix,
            lastChild,
            current,
            lines,
            colorIndex
        );


        if (!lastChild) {
            lines.add(childPrefix + "|");
            lines.add(childPrefix + "|");
        }
    }
}
void BranchService::listBranches(MyArrayList<string>& lines) {
    workspace.checkRepositoryExists();

    BranchTree::BranchNode* root =
        repo.getBranchTree().getRoot();

    if (root == NULL)
        return;

    int colorIndex = 0;

    generateBranchTree(
        root,
        "",
        true,
        repo.getCurrentBranchName(),
        lines,
        colorIndex
    );
}

void BranchService::checkoutBranch(const string& target) {
    workspace.checkRepositoryExists();

    if (!repo.hasCommits())
        throw VcsException("No commits yet");

    if (repo.isMerging())
        throw VcsException("Merge in progress, resolve conflicts first");

    workspace.checkCleanState();

    bool isBranch = repo.getRefTable().hasBranch(target);

    if (isBranch && !repo.isHeadDetached() &&
        target == repo.getCurrentBranchName()) {
        throw VcsException("Already on branch: " + target);
    }

    string targetCommitId;

    if (isBranch) {
        targetCommitId =
            repo.getRefTable().getBranchCommitId(target);
    }
    else {
        if (repo.getCommits().search(target) == NULL) {
            throw VcsException("No such branch or commit: " + target);
        }

        targetCommitId = target;
    }

    workspace.checkoutFiles(
        repo.getCurrentCommitId(),
        targetCommitId
    );

    if (isBranch) {
        repo.setHeadBranch(target);
    }
    else {
        repo.setHeadDetached(targetCommitId);
    }

    storage.save(repo);
}

bool BranchService::hasBranch(const string& name) {
    workspace.checkRepositoryExists();

    return repo.getRefTable().hasBranch(name);
}
