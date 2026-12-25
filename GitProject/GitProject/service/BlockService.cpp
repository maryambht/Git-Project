#include "BlockService.h"
#include "../algorithms/Hasher.h"
#include "../exception/VcsException.h"

BlockService::BlockService(Repository& repo, RepositoryStorage& storage,
    WorkspaceService& workspace, IChunker& chunker, IChunkComparator& comparator)
    : repo(repo), storage(storage), workspace(workspace), chunker(chunker),
    comparator(comparator) {
}

void BlockService::chunkAndHash(const string& content, MyArrayList<Chunk>& chunks) {
    chunker.split(content, chunks);
    Hasher::hashChunks(content, chunks);
}

int BlockService::analyze(const string& path, MyArrayList<Chunk>& result) {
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


    MyArrayList<Chunk> previousChunks;

    if (tracked != NULL)
        chunkAndHash(workspace.readCommitContent(commitId, path), previousChunks);

    return comparator.compare(previousChunks, currentChunks, result);
}
