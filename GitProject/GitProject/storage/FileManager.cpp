#include "FileManager.h"
#include "../exception/VcsException.h"
#include <filesystem>
#include <fstream>

using namespace std;
namespace fs = filesystem;

bool FileManager::exists(string path) {
    return fs::exists(path);
}

bool FileManager::isDirectory(string path) {
    return fs::is_directory(path);
}

string FileManager::readFile(string path) {
    if (!exists(path) || isDirectory(path))
        throw VcsException("Invalid file path: " + path);

    ifstream file(path, ios::binary);

    if (!file.is_open())
        throw VcsException("Cannot open file: " + path);

    string content;
    char ch;

    while (file.get(ch))
        content += ch;

    if (file.bad())
        throw VcsException("Cannot read file: " + path);

    return content;
}

void FileManager::writeFile(string path, string content) {
    if (isDirectory(path))
        throw VcsException("Path is a directory: " + path);

    ofstream file(path, ios::binary | ios::trunc);

    if (!file.is_open())
        throw VcsException("Cannot open file: " + path);

    file.write(content.c_str(), content.size());

    if (!file.good())
        throw VcsException("Cannot write file: " + path);
}

void FileManager::copyFile(string sourcePath, string destinationPath) {
    if (!exists(sourcePath) || isDirectory(sourcePath))
        throw VcsException("Invalid source file: " + sourcePath);

    if (isDirectory(destinationPath))
        throw VcsException("Destination is a directory: " + destinationPath);

    try {
        fs::copy_file(
            sourcePath,
            destinationPath,
            fs::copy_options::overwrite_existing
        );
    }
    catch (fs::filesystem_error& error) {
        throw VcsException("Cannot copy file: " + sourcePath);
    }
}

void FileManager::deleteFile(string path) {
    if (!exists(path) || isDirectory(path))
        throw VcsException("Invalid file path: " + path);

    try {
        if (!fs::remove(path))
            throw VcsException("Cannot delete file: " + path);
    }
    catch (fs::filesystem_error& error) {
        throw VcsException("Cannot delete file: " + path);
    }
}

void FileManager::createDirectory(string path) {
    if (exists(path)) {
        if (isDirectory(path))
            return;

        throw VcsException("A file already exists at path: " + path);
    }

    try {
        fs::create_directories(path);
    }
    catch (fs::filesystem_error& error) {
        throw VcsException("Cannot create directory: " + path);
    }
}

void FileManager::deleteDirectory(string path) {
    if (!isDirectory(path))
        throw VcsException("Invalid directory path: " + path);

    try {
        if (!fs::remove(path))
            throw VcsException("Cannot delete directory: " + path);
    }
    catch (fs::filesystem_error& error) {
        throw VcsException("Cannot delete directory: " + path);
    }
}
void FileManager::listFiles(
    string directory,
    string ignoredDirectory,
    MyArrayList<string>& relativePaths
) {
    if (!isDirectory(directory))
        throw VcsException("Invalid directory: " + directory);

    try {
        fs::recursive_directory_iterator it(directory);
        fs::recursive_directory_iterator end;

        while (it != end) {
            string name = it->path().filename().string();

            if (!ignoredDirectory.empty() && name == ignoredDirectory) {
                if (it->is_directory())
                    it.disable_recursion_pending();
            }
            else if (it->is_regular_file()) {
                fs::path relativePath = fs::relative(it->path(), directory);
                relativePaths.add(relativePath.string());
            }

            ++it;
        }
    }
    catch (fs::filesystem_error& error) {
        throw VcsException("Cannot list files: " + directory);
    }
}


void FileManager::listWorkingFiles(MyArrayList<string>& paths) {
    fs::path root = fs::current_path();

    for (fs::recursive_directory_iterator it(root), end; it != end; ++it) {
        fs::path relative = fs::relative(it->path(), root);

        
        if (relative.begin()->string() == ".mygit") {
            if (it->is_directory())
                it.disable_recursion_pending();
            continue;
        }

        if (it->is_regular_file())
            paths.add(relative.generic_string());  
    }
}
