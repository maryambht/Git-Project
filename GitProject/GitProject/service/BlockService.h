#ifndef BLOCK_SERVICE_H
#define BLOCK_SERVICE_H

#include <string>
#include "../core/Repository.h"
#include "../core/Chunk.h"
#include "../storage/RepositoryStorage.h"
#include "../algorithms/IChunker.h"
#include "WorkspaceService.h"
using namespace std;

class BlockService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    WorkspaceService& workspace;
    IChunker& chunker;

    void chunkAndHash(const string& content, MyArrayList<Chunk>& chunks);

public:
    BlockService(Repository& repo, RepositoryStorage& storage,
        WorkspaceService& workspace, IChunker& chunker);

  
    void analyze(const string& path, MyArrayList<Chunk>& result);
};

#endif
