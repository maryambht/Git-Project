
#ifndef FILE_SERVICE_H
#define FILE_SERVICE_H

#include <string>
#include "../storage/RepositoryStorage.h"
#include "../dataStructers/MyArrayList.h"
#include "../dataStructers/FileTree.h"

using namespace std;

class FileService {
private:
    RepositoryStorage& storage;
    string currentDirectory;

    string parentOf(const string& path);
    string decodeEscapes(const string& text);
    void buildTree(FileTree& tree);
    void requireParentDirectory(const string& resolved, const string& original);
    string requireNotRoot(const string& resolved, const string& original);

public:
    FileService(RepositoryStorage& storage);

    string getCurrentDirectory();
    void validateCurrentDirectory();

    string resolvePath(const string& path);
    string resolveForGit(const string& path);

    bool touch(const string& path);
    void write(const string& path, const string& text, bool append);
    string cat(const string& path);
    void mkdir(const string& path);
    void cd(const string& path);
    void ls(const string& path, MyArrayList<string>& lines);
    void remove(const string& path, bool recursive);
    void tree(const string& path, MyArrayList<string>& lines);
};

#endif
