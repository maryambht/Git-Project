#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include"..\dataStructers\MyArrayList.h"
using namespace std;

class FileManager {
public:
    bool exists(string path);
    bool isDirectory(string path);

    string readFile(string path);
    void writeFile(string path, string content);
    void copyFile(string sourcePath, string destinationPath);
    void deleteFile(string path);
    void listFiles(string directory, string ignoredDirectory, MyArrayList<string>& relativePaths);
    void createDirectory(string path);
    void deleteDirectory(string path);
    void listWorkingFiles(MyArrayList<string>& paths);

    
};

#endif
