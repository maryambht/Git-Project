#include "BlockService.h"
#include "../algorithms/Hasher.h"
#include "../algorithms/HashComparator.h"
#include "../exception/VcsException.h"

BlockService::BlockService(Repository& repo, RepositoryStorage& storage,
    WorkspaceService& workspace, IChunker& chunker)
    : repo(repo), storage(storage), workspace(workspace), chunker(chunker) {
}

void BlockService::chunkAndHash(const string& content, MyArrayList<Chunk>& chunks) {
    chunker.split(content, chunks);
    Hasher::hashChunks(content, chunks);
}

void BlockService::analyze(const string& path, MyArrayList<Chunk>& result) {
    workspace.checkRepositoryExists();

    if (path.empty())
        throw VcsException("path must not be empty");

    if (!storage.workingFileExists(path))
        throw VcsException("file does not exist: " + path);

    string current = storage.readWorkingFile(path);

    MyArrayList<Chunk> currentChunks;
    chunkAndHash(current, currentChunks);

    string commitId = repo.getCurrentCommitId();
    Commit* head = commitId.empty() ? NULL : repo.getCommits().search(commitId);
    TrackedFile* tracked = (head == NULL) ? NULL : head->getFiles().search(path);

    if (tracked == NULL) {
        HashComparator::markAllNew(currentChunks, result);
        return;
    }

    string previous = workspace.readCommitContent(commitId, path);

    MyArrayList<Chunk> previousChunks;
    chunkAndHash(previous, previousChunks);

    HashComparator::compare(previousChunks, currentChunks, result);
}
