#include "GroqClient.h"
#include <cstdlib>
#include "../libs/nlohmann/json.hpp"

#include "../exception/VcsException.h"

GroqClient::GroqClient(HttpClient& http, const string& model)
    : http(http), model(model) {
}

// the key is only read from the environment, never stored
string GroqClient::readApiKey() {
    string key;

#ifdef _MSC_VER
    char* value = NULL;
    size_t length = 0;

    if (_dupenv_s(&value, &length, "GROQ_API_KEY") == 0 && value != NULL)
        key = value;

    free(value);
#else
    const char* value = getenv("GROQ_API_KEY");

    if (value != NULL)
        key = value;
#endif

    // spaces and line breaks must not reach the HTTP header
    string clean;

    for (size_t i = 0; i < key.size(); i++)
        if (key[i] > ' ' && key[i] < 127)
            clean += key[i];

    return clean;
}

string GroqClient::chat(const string& systemPrompt, const string& userPrompt) {
    string key = readApiKey();
    if (key.empty())
        throw VcsException("GROQ_API_KEY is not set (401). Set it and open a new terminal");

    nlohmann::json request = {
        {"model", model},
        {"messages", {
            {{"role", "system"}, {"content", systemPrompt}},
            {{"role", "user"}, {"content", userPrompt}}
        }}
    };
    string body = request.dump();

    HttpResponse response = http.postJson(
        "https://api.groq.com/openai/v1/chat/completions", key, body);

    nlohmann::json parsed;
    try { parsed = nlohmann::json::parse(response.body); }
    catch (...) { parsed = nlohmann::json(); }

    if (response.status == 401)
        throw VcsException("invalid API key (401), check GROQ_API_KEY");
    if (response.status == 429)
        throw VcsException("Groq request limit reached (429), try again later");
    string detail;
    string answer;
    try {
        if (parsed.is_object() && parsed.contains("error") && parsed["error"].is_object())
            detail = parsed["error"].value("message", string(""));
        if (response.status == 200 && parsed.is_object() && parsed.contains("choices") &&
            parsed["choices"].is_array() && !parsed["choices"].empty() &&
            parsed["choices"][0].is_object() && parsed["choices"][0].contains("message") &&
            parsed["choices"][0]["message"].is_object())
            answer = parsed["choices"][0]["message"].value("content", string(""));
    }
    catch (...) { /* malformed JSON: answer/detail stay empty */ }

    if (response.status != 200)
        throw VcsException("Groq service error (" + to_string(response.status) + ") " + detail);

    if (answer.empty())
        throw VcsException("Groq returned an empty or unreadable answer");
    return answer;
}
