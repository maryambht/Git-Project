
#include "DiffService.h"
#include "../algorithms/Hasher.h"
#include "../dataStructers/MyHashMap.h"
#include "../exception/VcsException.h"

static void addPath(
    MyHashMap<string>& seen,
    MyArrayList<string>& paths,
    const string& path
) {
    if (seen.search(path) == NULL) {
        seen.insert(path, "1");
        paths.add(path);
    }
}

DiffService::DiffService(
    Repository& repo,
    RepositoryStorage& storage,
    WorkspaceService& workspace,
    DiffEngine& diffEngine
) : repo(repo),
storage(storage),
workspace(workspace),
diffEngine(diffEngine) {
}

// accepts "./src/" the same as "src"
static string normalizePath(string path) {
    while (path.compare(0, 2, "./") == 0)
        path.erase(0, 2);

    while (path.size() > 1 && path[path.size() - 1] == '/')
        path.erase(path.size() - 1);

    return path.empty() ? "." : path;
}

void DiffService::diff(
    const string& path,
    bool staged,
    MyArrayList<FileChange>& result
) {
    workspace.checkRepositoryExists();

    if (path.empty())
        throw VcsException("path must not be empty");

    result.clear();

    string target = normalizePath(path);

    string headId = repo.getCurrentCommitId();

    MyHashMap<string> seen;
    MyArrayList<string> paths;

    MyArrayList<string> stagedKeys;
    MyArrayList<StagedFile> stagedValues;

    repo.getStaging().getAll(stagedKeys, stagedValues);

    for (int i = 0; i < stagedKeys.size(); i++)
        addPath(seen, paths, stagedKeys.get(i));

    if (!staged) {
        MyArrayList<string> workingFiles;

        storage.listWorkingFiles(workingFiles);

        for (int i = 0; i < workingFiles.size(); i++)
            addPath(seen, paths, workingFiles.get(i));

        Commit* head = headId.empty()
            ? NULL
            : repo.getCommits().search(headId);

        if (head != NULL) {
            MyArrayList<string> headKeys;
            MyArrayList<TrackedFile> headValues;

            head->getFiles().inorder(headKeys, headValues);

            for (int i = 0; i < headKeys.size(); i++)
                addPath(seen, paths, headKeys.get(i));
        }
    }

    paths.sort();

    for (int i = 0; i < paths.size(); i++) {
        string file = paths.get(i);

        if (!workspace.matchesPath(target, file))
            continue;

        StagedFile* stagedFile =
            repo.getStaging().search(file);

        TrackedFile* tracked =
            workspace.findInHead(file);

        bool oldExists = false;
        bool newExists = false;
        bool oldFromStaging = false;

        string oldHash = "";

        if (staged) {
            oldExists = (tracked != NULL);

            if (oldExists)
                oldHash = tracked->getFileHash();

            newExists =
                stagedFile != NULL && !stagedFile->isDeleted();
        }
        else {
            if (stagedFile != NULL) {
                oldExists = !stagedFile->isDeleted();
                oldFromStaging = oldExists;

                if (oldExists)
                    oldHash = stagedFile->getFileHash();
            }
            else {
                oldExists = (tracked != NULL);

                if (oldExists)
                    oldHash = tracked->getFileHash();
            }

            newExists = storage.workingFileExists(file);
        }

        if (!oldExists && !newExists)
            continue;

        string newContent = "";

        if (newExists) {
            newContent = staged
                ? storage.readStagedFile(file)
                : storage.readWorkingFile(file);

            if (oldExists &&
                !Hasher::isContentChanged(newContent, oldHash))
                continue;
        }

        string oldContent = "";

        if (oldExists) {
            oldContent = oldFromStaging
                ? storage.readStagedFile(file)
                : workspace.readCommitContent(headId, file);
        }

        ChangeType::Type type = ChangeType::MODIFIED;

        if (!oldExists)
            type = ChangeType::ADDED;
        else if (!newExists)
            type = ChangeType::DELETED;

        FileChange change(file, ChangeType(type));

        diffEngine.diffLines(
            oldContent,
            newContent,
            change.getLines()
        );

        result.add(change);
    }
}
