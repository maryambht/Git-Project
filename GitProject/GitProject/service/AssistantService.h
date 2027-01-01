#ifndef ASSISTANT_SERVICE_H
#define ASSISTANT_SERVICE_H

#include <string>
#include "GroqClient.h"
#include "CommitService.h"
#include "../core/Repository.h"
#include "../storage/RepositoryStorage.h"



using namespace std;

class AssistantService {
private:
    Repository& repo;
    RepositoryStorage& storage;
    CommitService& commitService;
    GroqClient& chat;

    string summarizeStagedChanges();
    static string takeFirstLines(const string& content, int limit);

public:
    AssistantService(Repository& repo, RepositoryStorage& storage,
        CommitService& commitService, GroqClient& chat);

    string generateCommitMessage();
    string prepareErrorExplanation(const string& command, const string& error);
};

#endif
