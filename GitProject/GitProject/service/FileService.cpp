
#include "FileService.h"
#include "../exception/VcsException.h"

static void splitPath(const string& path, MyArrayList<string>& parts) {
    string current;

    for (int i = 0; i < (int)path.size(); i++) {
        char c = path[i];

        if (c == '\\')
            c = '/';

        if (c == '/') {
            if (!current.empty())
                parts.add(current);

            current = "";
        }
        else {
            current += c;
        }
    }

    if (!current.empty())
        parts.add(current);
}

static string joinParts(MyArrayList<string>& parts) {
    string result;

    for (int i = 0; i < parts.size(); i++) {
        if (i > 0)
            result += "/";

        result += parts.get(i);
    }

    return result;
}

FileService::FileService(RepositoryStorage& storage)
    : storage(storage), currentDirectory("") {
}

string FileService::parentOf(const string& path) {
    size_t slash = path.rfind('/');

    if (slash == string::npos)
        return "";

    return path.substr(0, slash);
}

string FileService::decodeEscapes(const string& text) {
    string result;

    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] == '\\' && i + 1 < (int)text.size() &&
            (text[i + 1] == 'n' || text[i + 1] == '\\')) {
            result += (text[i + 1] == 'n') ? '\n' : '\\';

            i++;
        }
        else {
            result += text[i];
        }
    }

    return result;
}

void FileService::buildTree(FileTree& tree) {
    MyArrayList<string> directories;
    storage.listWorkingDirectories(directories);

    for (int i = 0; i < directories.size(); i++)
        tree.insert(directories.get(i), "folder");

    MyArrayList<string> files;
    storage.listWorkingFiles(files);

    for (int i = 0; i < files.size(); i++)
        tree.insert(files.get(i), "file");
}

void FileService::requireParentDirectory(const string& resolved, const string& original) {
    string parent = parentOf(resolved);

    if (!parent.empty() && !storage.workingDirectoryExists(parent))
        throw VcsException("no such directory: " + parentOf(original));
}

string FileService::requireNotRoot(const string& resolved, const string& original) {
    if (resolved.empty())
        throw VcsException("the root of the working area cannot be used here: " + original);

    return resolved;
}

string FileService::getCurrentDirectory() {
    return "/" + currentDirectory;
}

void FileService::validateCurrentDirectory() {
    while (!currentDirectory.empty() && !storage.workingDirectoryExists(currentDirectory))
        currentDirectory = parentOf(currentDirectory);
}

string FileService::resolvePath(const string& path) {
    MyArrayList<string> result;

    bool absolute = false;

    if (!path.empty() && (path[0] == '/' || path[0] == '\\'))
        absolute = true;

    if (!absolute)
        splitPath(currentDirectory, result);

    MyArrayList<string> parts;
    splitPath(path, parts);

    for (int i = 0; i < parts.size(); i++) {
        string part = parts.get(i);

        if (part == ".")
            continue;

        if (part == "..") {
            if (result.isEmpty())
                throw VcsException("path leaves the working area: " + path);

            result.removeLast();
            continue;
        }

        if (part.find(':') != string::npos)
            throw VcsException("invalid path: " + path);

        result.add(part);
    }

    if (!result.isEmpty() && result.get(0) == ".mygit")
        throw VcsException("access to .mygit is not allowed: " + path);

    return joinParts(result);
}

string FileService::resolveForGit(const string& path) {
    string resolved = resolvePath(path);

    if (resolved.empty())
        return ".";

    return resolved;
}

bool FileService::touch(const string& path) {
    string resolved = requireNotRoot(resolvePath(path), path);

    if (storage.workingDirectoryExists(resolved))
        throw VcsException("a directory with this name already exists: " + path);

    if (storage.workingFileExists(resolved))
        return false;

    requireParentDirectory(resolved, path);
    storage.writeWorkingFile(resolved, "");

    return true;
}

void FileService::write(const string& path, const string& text, bool append) {
    string resolved = requireNotRoot(resolvePath(path), path);

    if (storage.workingDirectoryExists(resolved))
        throw VcsException("is a directory: " + path);

    requireParentDirectory(resolved, path);

    string content = decodeEscapes(text);

    if (append && storage.workingFileExists(resolved))
        content = storage.readWorkingFile(resolved) + content;

    storage.writeWorkingFile(resolved, content);
}

string FileService::cat(const string& path) {
    string resolved = requireNotRoot(resolvePath(path), path);

    if (storage.workingDirectoryExists(resolved))
        throw VcsException("is a directory: " + path);

    if (!storage.workingFileExists(resolved))
        throw VcsException("no such file: " + path);

    return storage.readWorkingFile(resolved);
}

void FileService::mkdir(const string& path) {
    string resolved = requireNotRoot(resolvePath(path), path);

    if (storage.workingFileExists(resolved) || storage.workingDirectoryExists(resolved))
        throw VcsException("already exists: " + path);

    requireParentDirectory(resolved, path);
    storage.createWorkingDirectory(resolved);
}

void FileService::cd(const string& path) {
    string resolved = resolvePath(path);

    if (!resolved.empty() && !storage.workingDirectoryExists(resolved)) {
        if (storage.workingFileExists(resolved))
            throw VcsException("not a directory: " + path);

        throw VcsException("no such directory: " + path);
    }

    currentDirectory = resolved;
}

void FileService::ls(const string& path, MyArrayList<string>& lines) {
    string resolved = resolvePath(path);

    FileTree fileTree;
    buildTree(fileTree);

    FileTree::FileNode* node = fileTree.find(resolved);

    if (node == NULL)
        throw VcsException("no such file or directory: " + path);

    if (node->getType() == "file") {
        lines.add(node->name);
        return;
    }

    fileTree.listChildren(node, lines);
}

void FileService::remove(const string& path, bool recursive) {
    string resolved = resolvePath(path);

    if (resolved.empty())
        throw VcsException("the root of the working area cannot be removed");

    if (recursive) {
        if (storage.workingFileExists(resolved))
            throw VcsException("not a directory: " + path);

        if (!storage.workingDirectoryExists(resolved))
            throw VcsException("no such directory: " + path);

        storage.deleteWorkingDirectory(resolved);
        validateCurrentDirectory();
        return;
    }

    if (storage.workingDirectoryExists(resolved))
        throw VcsException("is a directory (use rm -r): " + path);

    if (!storage.workingFileExists(resolved))
        throw VcsException("no such file: " + path);

    storage.onlydeleteWorkingFile(resolved);
}

void FileService::tree(const string& path, MyArrayList<string>& lines) {
    string resolved = resolvePath(path);

    FileTree fileTree;
    buildTree(fileTree);

    FileTree::FileNode* node = fileTree.find(resolved);

    if (node == NULL)
        throw VcsException("no such directory: " + path);

    if (node->getType() == "file")
        throw VcsException("not a directory: " + path);

    lines.add("/" + resolved);
    fileTree.generateTree(node, "", lines);

    int directories = 0;
    int files = 0;

    fileTree.count(node, directories, files);

    lines.add("");
    lines.add(to_string(directories) + " directories, " +
        to_string(files) + " files");
}
