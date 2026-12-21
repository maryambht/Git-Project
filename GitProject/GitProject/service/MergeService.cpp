#include "MergeService.h"
#include"../algorithms/DiffEngine.h"
void MergeService::handleChange(
    const string& path,
    ChangeType::Type sourceChange,
    const string& baseHash,
    const string& sourceHash,
    Commit* ours,
    const string& theirId,
    MergeState& state
) {
    TrackedFile* ourFile = ours->getFiles().search(path);

    string ourHash = "";

    if (ourFile != NULL)
        ourHash = ourFile->getFileHash();

    bool deletedInSource = (sourceChange == ChangeType::DELETED);

    bool alreadyApplied = false;

    if (deletedInSource) {
        if (ourFile == NULL)
            alreadyApplied = true;
    }
    else {
        if (ourFile != NULL && ourHash == sourceHash)
            alreadyApplied = true;
    }

    if (alreadyApplied)
        return;

    bool untouchedByOurs = false;

    if (sourceChange == ChangeType::ADDED) {
        if (ourFile == NULL)
            untouchedByOurs = true;
    }
    else {
        if (ourFile != NULL && ourHash == baseHash)
            untouchedByOurs = true;
    }

    if (untouchedByOurs) {
        if (deletedInSource)
            workspace.stageDeletion(path);
        else {
            ChangeType::Type type = ChangeType::MODIFIED;

            if (ourFile == NULL)
                type = ChangeType::ADDED;

            workspace.stageCommitVersion(theirId, path, type);
        }

        return;
    }

    string oursContent = "";

    if (ourFile != NULL)
        oursContent = workspace.readCommitContent(ours->getCommitHash(), path);

    string theirsContent = "";

    if (!deletedInSource)
        theirsContent = workspace.readCommitContent(theirId, path);

    storage.writeWorkingFile(
        path,
        DiffEngine::createConflict(oursContent, theirsContent)
    );

    state.addConflict(
        Conflict(path, ourHash, deletedInSource ? "" : sourceHash)
    );
}