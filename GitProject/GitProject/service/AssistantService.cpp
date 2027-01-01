#include "AssistantService.h"
#include "../exception/VcsException.h"

static const int MAX_LINES_PER_FILE = 200;

AssistantService::AssistantService(Repository& repo, RepositoryStorage& storage,
    CommitService& commitService, GroqClient& chat)
    : repo(repo), storage(storage), commitService(commitService), chat(chat) {
}

string AssistantService::takeFirstLines(const string& content, int limit) {
    size_t end = 0;

    for (int line = 0; line < limit; line++) {
        end = content.find('\n', end);

        if (end == string::npos)
            return content;

        end++;
    }

    return content.substr(0, end);
}

string AssistantService::summarizeStagedChanges() {
    MyArrayList<string> paths;
    MyArrayList<StagedFile> files;
    repo.getStaging().getAll(paths, files);

    string text;

    for (int i = 0; i < files.size(); i++) {
        StagedFile& file = files.get(i);

        if (i > 0)
            text += "\n\n";

        text += file.isAdded() ? "ADDED " : file.isModified() ? "MODIFIED " : "DELETED ";
        text += file.getRelativePath();

        if (!file.isDeleted())
            text += "\n--- new content ---\n" + takeFirstLines(
                storage.readStagedFile(file.getRelativePath()), MAX_LINES_PER_FILE);
    }

    return text;
}

string AssistantService::generateCommitMessage() {
    commitService.checkCanCommit();

    string answer = chat.chat(
        "You write commit messages. Reply with only one English line in "
        "Conventional Commits style (type: summary), under 72 characters.",
        summarizeStagedChanges());

    const char* junk = " \t\r\n\"'`";
    size_t start = answer.find_first_not_of(junk);

    if (start == string::npos)
        throw VcsException("Groq returned an empty message");

    answer = answer.substr(start);
    answer = answer.substr(0, answer.find('\n'));
    return answer.substr(0, answer.find_last_not_of(junk) + 1);
}

string AssistantService::prepareErrorExplanation(const string& command, const string& error) {

    return chat.chat(
        "The program is a small Git-like command line tool. Explain the cause of "
        "the error and how to fix it in at most three sentences, in Persian.",
        "Command: " + command + "\nError: " + error);
}
