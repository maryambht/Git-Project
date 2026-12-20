
#include "Conflict.h"

Conflict::Conflict() {
}
Conflict::Conflict(const string& filePath, const string& oursHash, const string& theirsHash)
    : filePath(filePath), oursHash(oursHash), theirsHash(theirsHash) {
}

const string& Conflict::getFilePath() const {
    return filePath;
}

const string& Conflict::getOursHash() const {
    return oursHash;
}

const string& Conflict::getTheirsHash() const {
    return theirsHash;
}

bool Conflict::isOursExists() const {
    if (!oursHash.empty())
        return true;
    else
        return false;

}
bool Conflict::isTheirsExists() const {
    if (!theirsHash.empty())
        return true;
    else
        return false;
}
