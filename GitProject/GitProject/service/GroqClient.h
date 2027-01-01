#ifndef GROQ_CLIENT_H
#define GROQ_CLIENT_H

#include <string>
#include"../service/HttpClient.h"


using namespace std;

class GroqClient {
private:
    HttpClient& http;
    string model;

    static string readApiKey();

public:
    GroqClient(HttpClient& http, const string& model = "openai/gpt-oss-20b");

    string chat(const string& systemPrompt, const string& userPrompt);
};

#endif
