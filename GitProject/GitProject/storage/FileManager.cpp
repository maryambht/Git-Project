#include "FileManager.h"
#include <filesystem>
#include <fstream>
#include "../exception/VcsException.h"

namespace fs = std::filesystem;

namespace {

    const string META = ".mygit";

    fs::path resolveRoot(const string& rootPath) {
        fs::path p = fs::absolute(fs::path(rootPath)).lexically_normal();
        if (!p.has_filename())
            p = p.parent_path();
        return p;
    }


    fs::path safeRelative(const string& relative) {
        fs::path p(relative);

        if (relative.empty() || p.is_absolute() || p.has_root_name() || p.has_root_directory())
            throw VcsException("invalid path: " + relative);

        bool first = true;
        for (const fs::path& part : p) {
            string name = part.string();
            if (name == ".." || name == "." || (first && name == META))
                throw VcsException("invalid path: " + relative);
            first = false;
        }
        return p;
    }

    bool isFile(const fs::path& p) {
        error_code ec;
        return fs::is_regular_file(p, ec);
    }

    bool isDir(const fs::path& p) {
        error_code ec;
        return fs::is_directory(p, ec);
    }

    void check(const error_code& ec, const string& what) {
        if (ec)
            throw VcsException(what + ": " + ec.message());
    }

  

    string readAll(const fs::path& file) {
        ifstream in(file, ios::binary);
        if (!in)
            throw VcsException("cannot read file: " + file.string());

        in.seekg(0, ios::end);
        streamoff size = in.tellg();
        in.seekg(0, ios::beg);

        string content((size_t)size, '\0');
        if (size > 0)
            in.read(&content[0], size);

        return content;
    }

    bool readIfExists(const fs::path& file, string& content) {
        if (!isFile(file))
            return false;
        content = readAll(file);
        return true;
    }

    void writeAll(const fs::path& file, const string& content) {
        error_code ec;

        if (file.has_parent_path()) {
            fs::create_directories(file.parent_path(), ec);
            check(ec, "cannot create directory");
        }

        ofstream out(file, ios::binary | ios::trunc);
        if (!out)
            throw VcsException("cannot write file: " + file.string());

        out.write(content.data(), (streamsize)content.size());
        if (!out)
            throw VcsException("cannot write file: " + file.string());
    }

  
    void removeEmptyParents(fs::path dir, const fs::path& stop) {
        error_code ec;

        while (!dir.empty() && dir != stop && dir != dir.parent_path()) {
            bool empty = fs::is_empty(dir, ec);
            if (ec || !empty)
                break;

            fs::remove(dir, ec);
            if (ec)
                break;
            dir = dir.parent_path();
        }
    }

    bool nextLine(const string& text, size_t& pos, string& line) {
        if (pos >= text.size())
            return false;

        size_t end = text.find('\n', pos);
        if (end == string::npos)
            end = text.size();

        line = text.substr(pos, end - pos);
        pos = end + 1;

        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        return true;
    }

    void splitKey(const string& line, string& key, string& value) {
        size_t space = line.find(' ');
        if (space == string::npos) {
            key = line;
            value = "";
        }
        else {
            key = line.substr(0, space);
            value = line.substr(space + 1);
        }
    }

    string takeField(string& rest) {
        size_t space = rest.find(' ');
        string field;

        if (space == string::npos) {
            field = rest;
            rest = "";
        }
        else {
            field = rest.substr(0, space);
            rest = rest.substr(space + 1);
        }
        return field;
    }

    string dash(const string& value) {
        return value.empty() ? string("-") : value;
    }

    string undash(const string& value) {
        return value == "-" ? string("") : value;
    }

    string serializeCommit(Commit& commit) {
        MyArrayList<string> keys;
        MyArrayList<TrackedFile> values;
        commit.getFiles().inorder(keys, values);

        string text = "hash " + commit.getCommitHash() + "\n";
        text += "parent " + commit.getParentHash() + "\n";
        text += "author " + commit.getAuthor() + "\n";
        text += "timestamp " + to_string(commit.getTimestamp()) + "\n";
        text += "files " + to_string(values.size()) + "\n";

        for (int i = 0; i < values.size(); i++) {
            TrackedFile& file = values.get(i);
            text += "file " + file.getFileHash() + " " + dash(file.getSourceCommitId())
                + " " + file.getRelativePath() + "\n";
        }

      
        text += "message\n" + commit.getMessage();
        return text;
    }

    Commit parseCommit(const string& text) {
        string hash, parent, author, message;
        long long timestamp = 0;
        MyArrayList<TrackedFile> files;

        size_t pos = 0;
        string line, key, value;

        while (nextLine(text, pos, line)) {
            if (line == "message") {
                message = pos < text.size() ? text.substr(pos) : string("");
                break;
            }

            splitKey(line, key, value);

            if (key == "hash")
                hash = value;
            else if (key == "parent")
                parent = value;
            else if (key == "author")
                author = value;
            else if (key == "timestamp")
                timestamp = stoll(value);
            else if (key == "file") {
                string fileHash = takeField(value);
                string source = undash(takeField(value));
                string path = value;

                if (source.empty())
                    files.add(TrackedFile(path, fileHash));
                else
                    files.add(TrackedFile(path, fileHash, source));
            }
        }

        Commit commit(hash, parent, author, timestamp, message);
        for (int i = 0; i < files.size(); i++)
            commit.getFiles().insert(files.get(i).getRelativePath(), files.get(i));

        return commit;
    }


    void makeLayout(const fs::path& root) {
        fs::path meta = root / META;
        error_code ec;

        fs::create_directories(meta / "staging" / "files", ec);
        check(ec, "cannot create repository");
        fs::create_directories(meta / "refs" / "heads", ec);
        check(ec, "cannot create repository");
        fs::create_directories(meta / "commits", ec);
        check(ec, "cannot create repository");
        fs::create_directories(meta / "pull-requests", ec);
        check(ec, "cannot create repository");
    }

    

    void saveTo(const fs::path& root, Repository& repo) {
        fs::path meta = root / META;

     
        string headType = repo.isHeadDetached() ? "detached " : "ref ";
        writeAll(meta / "HEAD", headType + repo.getHead() + "\n");

    
        Config& config = repo.getConfig();
        writeAll(meta / "config",
            "name " + config.getUserName() + "\n" +
            "email " + config.getUserEmail() + "\n" +
            "remote " + config.getRemotePath() + "\n");

      
        MyArrayList<string> names;
        repo.getRefTable().getBranchNames(names);
        for (int i = 0; i < names.size(); i++)
            writeAll(meta / "refs" / "heads" / names.get(i),
                repo.getRefTable().getBranchCommitId(names.get(i)) + "\n");


        MyArrayList<BranchTree::BranchNode*> nodes;
        repo.getBranchTree().getAllBranches(nodes);

        string branches;
        for (int i = 0; i < nodes.size(); i++) {
            BranchTree::BranchNode* node = nodes.get(i);
            string parentName = node->parent == NULL ? string("") : node->parent->name;

            branches += "branch " + node->name + " " + dash(parentName) + " " + dash(node->forkCommitId) + "\n";

            LinkedListNode<string>* current = node->commits.getHead();
            while (current != NULL) {
                branches += "commit " + current->value + "\n";
                current = current->next;
            }
        }
        writeAll(meta / "branches", branches);

        MyArrayList<UndoRecord> undoEntries;
        repo.getUndoStack().copyAll(undoEntries);
        string undoText;
        for (int i = 0; i < undoEntries.size(); i++)
            undoText += undoEntries.get(i).branch + " " + dash(undoEntries.get(i).commitId) + "\n";
        writeAll(meta / "UNDO_STACK", undoText);


        MyArrayList<Commit*> commits;
        repo.getCommits().getAll(commits);

        for (int i = 0; i < commits.size(); i++) {
            fs::path metaFile = meta / "commits" / commits.get(i)->getCommitHash() / "meta";
            if (!isFile(metaFile))
                writeAll(metaFile, serializeCommit(*commits.get(i)));
        }

     
        MyArrayList<string> stagedKeys;
        MyArrayList<StagedFile> stagedValues;
        repo.getStaging().getAll(stagedKeys, stagedValues);

        string index;
        for (int i = 0; i < stagedValues.size(); i++) {
            StagedFile& staged = stagedValues.get(i);
            char type = staged.isAdded() ? 'A' : (staged.isModified() ? 'M' : 'D');
            index += string(1, type) + " " + staged.getFileHash() + " " + staged.getRelativePath() + "\n";
        }
        writeAll(meta / "staging" / "index", index);

   
        fs::path mergeFile = meta / "MERGE_STATE";
        if (repo.isMerging()) {
            MergeState& state = repo.getMergeState();

            string text = "incoming " + state.getIncomingBranch() + "\n";
            text += "current " + state.getCurrentBranch() + "\n";
            text += "currentCommit " + state.getCurrentCommitId() + "\n";
            text += "incomingCommit " + state.getIncomingCommitId() + "\n";
            text += "base " + state.getMergeBaseCommitId() + "\n";

            for (int i = 0; i < state.getConflicts().size(); i++) {
                Conflict& conflict = state.getConflicts().get(i);
                text += "conflict " + dash(conflict.getOursHash()) + " " + dash(conflict.getTheirsHash())
                    + " " + conflict.getFilePath() + "\n";
            }
            writeAll(mergeFile, text);
        }
        else {
            error_code ec;
            fs::remove(mergeFile, ec);
        }

      
        for (int i = 0; i < repo.getPullRequests().size(); i++) {
            PullRequest& request = repo.getPullRequests().get(i);

            writeAll(meta / "pull-requests" / to_string(request.getId()),
                "id " + to_string(request.getId()) + "\n" +
                "source " + request.getSourceBranch() + "\n" +
                "target " + request.getTargetBranch() + "\n" +
                "status " + request.getStatus() + "\n" +
                "title " + request.getTitle() + "\n");
        }
    }



    void loadHead(const fs::path& meta, Repository& repo) {
        string text;
        if (!readIfExists(meta / "HEAD", text))
            return;

        size_t pos = 0;
        string line, key, value;
        if (!nextLine(text, pos, line))
            return;

        splitKey(line, key, value);
        if (key == "detached")
            repo.setHeadDetached(value);
        else if (key == "ref" && !value.empty())
            repo.setHeadBranch(value);
    }

    void loadConfig(const fs::path& meta, Repository& repo) {
        string text;
        if (!readIfExists(meta / "config", text))
            return;

        string name, email, remote;
        size_t pos = 0;
        string line, key, value;

        while (nextLine(text, pos, line)) {
            splitKey(line, key, value);
            if (key == "name")
                name = value;
            else if (key == "email")
                email = value;
            else if (key == "remote")
                remote = value;
        }

        repo.getConfig().registerUser(name, email);
        if (!remote.empty())
            repo.getConfig().setRemote(remote);
    }

    void loadRefs(const fs::path& meta, Repository& repo) {
        error_code ec;

        for (fs::directory_iterator it(meta / "refs" / "heads", ec), end; !ec && it != end; it.increment(ec)) {
            if (!isFile(it->path()))
                continue;

            string text = readAll(it->path());
            size_t pos = 0;
            string id;
            nextLine(text, pos, id);

            repo.getRefTable().setBranchCommitId(it->path().filename().string(), id);
        }
    }

    void loadBranches(const fs::path& meta, Repository& repo) {
        string text;
        if (!readIfExists(meta / "branches", text))
            return;

        size_t pos = 0;
        string line, key, value, currentBranch;

        while (nextLine(text, pos, line)) {
            splitKey(line, key, value);

            if (key == "branch") {
                string name = takeField(value);
                string parent = undash(takeField(value));
                string fork = undash(value);

               
                if (!parent.empty())
                    repo.getBranchTree().createBranch(name, parent, fork);
                currentBranch = name;
            }
            else if (key == "commit" && !currentBranch.empty()) {
                repo.getBranchTree().addCommit(currentBranch, value);
            }
        }
    }

    void loadCommits(const fs::path& meta, Repository& repo) {
        MyArrayList<string> ids;
        error_code ec;

        for (fs::directory_iterator it(meta / "commits", ec), end; !ec && it != end; it.increment(ec)) {
            if (isFile(it->path() / "meta"))
                ids.add(it->path().filename().string());
        }

       
        ids.sort();

        MyArrayList<Commit> values;
        for (int i = 0; i < ids.size(); i++)
            values.add(parseCommit(readAll(meta / "commits" / ids.get(i) / "meta")));

        repo.getCommits().sortedArrayToBST(ids, values);
    }

    void loadStaging(const fs::path& meta, Repository& repo) {
        string text;
        if (!readIfExists(meta / "staging" / "index", text))
            return;

        size_t pos = 0;
        string line;

        while (nextLine(text, pos, line)) {
            if (line.size() < 3)
                continue;

            char type = line[0];
            string rest = line.substr(2);
            string hash = takeField(rest);
            string path = rest;

            ChangeType::Type changeType = ChangeType::DELETED;
            if (type == 'A')
                changeType = ChangeType::ADDED;
            else if (type == 'M')
                changeType = ChangeType::MODIFIED;

            repo.getStaging().add(StagedFile(path, ChangeType(changeType), hash));
        }
    }

    void loadMergeState(const fs::path& meta, Repository& repo) {
        string text;
        if (!readIfExists(meta / "MERGE_STATE", text))
            return;

        string incoming, current, currentCommit, incomingCommit, base;
        MyArrayList<Conflict> conflicts;

        size_t pos = 0;
        string line, key, value;

        while (nextLine(text, pos, line)) {
            splitKey(line, key, value);

            if (key == "incoming")
                incoming = value;
            else if (key == "current")
                current = value;
            else if (key == "currentCommit")
                currentCommit = value;
            else if (key == "incomingCommit")
                incomingCommit = value;
            else if (key == "base")
                base = value;
            else if (key == "conflict") {
                string ours = undash(takeField(value));
                string theirs = undash(takeField(value));
                conflicts.add(Conflict(value, ours, theirs));
            }
        }

        MergeState state(incoming, current, currentCommit, incomingCommit, base);
        for (int i = 0; i < conflicts.size(); i++)
            state.addConflict(conflicts.get(i));

        repo.startMerge(state);
    }

    void loadPullRequests(const fs::path& meta, Repository& repo) {
     
        for (int id = 1; ; id++) {
            string text;
            if (!readIfExists(meta / "pull-requests" / to_string(id), text))
                break;

            string source, target, status, title;
            size_t pos = 0;
            string line, key, value;

            while (nextLine(text, pos, line)) {
                splitKey(line, key, value);
                if (key == "source")
                    source = value;
                else if (key == "target")
                    target = value;
                else if (key == "status")
                    status = value;
                else if (key == "title")
                    title = value;
            }

            PullRequest request(id, title, source, target);
            if (!status.empty())
                request.setStatus(status);
            repo.getPullRequests().add(request);
        }
    }


    void loadUndoStack(const fs::path& meta, Repository& repo) {
        string text;
        repo.getUndoStack().clear();
        if (!readIfExists(meta / "UNDO_STACK", text)) return;
        size_t pos = 0; string line;
        while (nextLine(text, pos, line)) {
            if (line.empty()) continue;
            string br = takeField(line);
            repo.getUndoStack().push(UndoRecord(br, undash(line)));
        }
    }

    void loadFrom(const fs::path& root, Repository& repo) {
        fs::path meta = root / META;

        loadHead(meta, repo);
        loadConfig(meta, repo);
        loadRefs(meta, repo);
        loadBranches(meta, repo);
        loadCommits(meta, repo);
        loadStaging(meta, repo);
        loadMergeState(meta, repo);
        loadPullRequests(meta, repo);
        loadUndoStack(meta, repo);

    }

    void copyDirectory(const fs::path& from, const fs::path& to) {
        if (!isDir(from))
            return;

        error_code ec;
        fs::create_directories(to, ec);
        check(ec, "cannot create directory");

        fs::copy(from, to, fs::copy_options::recursive | fs::copy_options::overwrite_existing, ec);
        check(ec, "cannot copy files");
    }

} 



FileManager::FileManager(const string& rootPath) : rootPath(rootPath) {
}

bool FileManager::repositoryExists() {
    return isDir(resolveRoot(rootPath) / META);
}

void FileManager::createLayout() {
    makeLayout(resolveRoot(rootPath));
}

void FileManager::load(Repository& repo) {
    loadFrom(resolveRoot(rootPath), repo);
}

void FileManager::save(Repository& repo) {
    saveTo(resolveRoot(rootPath), repo);
}



void FileManager::listWorkingFiles(MyArrayList<string>& paths) {
    fs::path root = resolveRoot(rootPath);
    error_code ec;

    for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
        fs::path relative = it->path().lexically_relative(root);


        if (relative.begin()->string() == META) {
            if (it->is_directory())
                it.disable_recursion_pending();
            continue;
        }

        if (isFile(it->path()))
            paths.add(relative.generic_string());
    }

    paths.sort();
}

bool FileManager::workingFileExists(const string& path) {
    return isFile(resolveRoot(rootPath) / safeRelative(path));
}

string FileManager::readWorkingFile(const string& path) {
    return readAll(resolveRoot(rootPath) / safeRelative(path));
}

void FileManager::writeWorkingFile(const string& path, const string& content) {
    writeAll(resolveRoot(rootPath) / safeRelative(path), content);
}

void FileManager::deleteWorkingFile(const string& path) {
    fs::path root = resolveRoot(rootPath);
    fs::path file = root / safeRelative(path);

    error_code ec;
    fs::remove(file, ec);
    check(ec, "cannot delete file");

    removeEmptyParents(file.parent_path(), root);
}

void FileManager::listWorkingDirectories(MyArrayList<string>& paths) {
    fs::path root = resolveRoot(rootPath);
    error_code ec;

    for (fs::recursive_directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
        fs::path relative = it->path().lexically_relative(root);

        if (relative.begin()->string() == META) {
            if (it->is_directory())
                it.disable_recursion_pending();
            continue;
        }

        if (isDir(it->path()))
            paths.add(relative.generic_string());
    }

    paths.sort();
}

bool FileManager::workingDirectoryExists(const string& path) {
    return isDir(resolveRoot(rootPath) / safeRelative(path));
}

void FileManager::createWorkingDirectory(const string& path) {
    fs::path directory = resolveRoot(rootPath) / safeRelative(path);

    if (isFile(directory))
        throw VcsException("a file with this name already exists: " + path);

    error_code ec;
    fs::create_directories(directory, ec);
    check(ec, "cannot create directory");
}

void FileManager::deleteWorkingDirectory(const string& path) {
    fs::path directory = resolveRoot(rootPath) / safeRelative(path);

    if (!isDir(directory))
        throw VcsException("directory does not exist: " + path);

    error_code ec;
    fs::remove_all(directory, ec);
    check(ec, "cannot delete directory");
}

void FileManager::onlydeleteWorkingFile(const string& path) {
    fs::path file = resolveRoot(rootPath) / safeRelative(path);

    error_code ec;
    fs::remove(file, ec);
    check(ec, "cannot delete file");
}

void FileManager::writeStagedFile(const string& path, const string& content) {
    writeAll(resolveRoot(rootPath) / META / "staging" / "files" / safeRelative(path), content);
}

string FileManager::readStagedFile(const string& path) {
    return readAll(resolveRoot(rootPath) / META / "staging" / "files" / safeRelative(path));
}

void FileManager::clearStagedFiles() {
    fs::path files = resolveRoot(rootPath) / META / "staging" / "files";
    error_code ec;

    fs::remove_all(files, ec);
    check(ec, "cannot clear staging area");

    fs::create_directories(files, ec);
    check(ec, "cannot clear staging area");
}


void FileManager::writeCommitFile(const string& commitId, const string& path, const string& content) {
    writeAll(resolveRoot(rootPath) / META / "commits" / commitId / "files" / safeRelative(path), content);
}

string FileManager::readCommitFile(const string& commitId, const string& path) {
    return readAll(resolveRoot(rootPath) / META / "commits" / commitId / "files" / safeRelative(path));
}



bool FileManager::remoteExists(const string& remotePath) {
    return isDir(resolveRoot(remotePath) / META);
}

void FileManager::createRemoteLayout(const string& remotePath) {
    makeLayout(resolveRoot(remotePath));
}

void FileManager::loadRemote(const string& remotePath, Repository& remoteRepo) {
    loadFrom(resolveRoot(remotePath), remoteRepo);
}

void FileManager::saveRemote(const string& remotePath, Repository& remoteRepo) {
    saveTo(resolveRoot(remotePath), remoteRepo);
}

void FileManager::copyCommitToRemote(const string& remotePath, const string& commitId) {
    copyDirectory(
        resolveRoot(rootPath) / META / "commits" / commitId / "files",
        resolveRoot(remotePath) / META / "commits" / commitId / "files");
}

void FileManager::copyCommitFromRemote(const string& remotePath, const string& commitId) {
    copyDirectory(
        resolveRoot(remotePath) / META / "commits" / commitId / "files",
        resolveRoot(rootPath) / META / "commits" / commitId / "files");
}

void FileManager::copyRepository(const string& fromPath, const string& toPath) {
    fs::path from = resolveRoot(fromPath) / META;
    fs::path to = resolveRoot(toPath) / META;

    if (!isDir(from))
        throw VcsException("source repository does not exist: " + fromPath);
    if (isDir(to))
        throw VcsException("destination already contains a repository: " + toPath);

    copyDirectory(from, to);

}

void FileManager::deleteStagedFile(const string& path) {
    fs::path base = resolveRoot(rootPath) / META / "staging" / "files";
    fs::path file = base / safeRelative(path);

    error_code ec;

    fs::remove(file, ec);

    check(ec, "cannot delete staged file");

    removeEmptyParents(file.parent_path(), base);
}

bool FileManager::isDirectoryEmptyOrMissing(const string& path) {
    fs::path target = resolveRoot(path);
    error_code ec;

    if (!fs::exists(target, ec))
        return true;
    if (!isDir(target))
        return false;

    return fs::is_empty(target, ec);
}