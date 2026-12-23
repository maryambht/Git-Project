#ifndef GROQ_CLIENT_H
#define GROQ_CLIENT_H

#include <string>
#include "../storage/RepositoryStorage.h"

using namespace std;

class GroqClient {
private:
    RepositoryStorage& storage;

    string readApiKey();

public:
    GroqClient(RepositoryStorage& storage);

    string chat(const string& systemPrompt, const string& userPrompt);
};

#endif