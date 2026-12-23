#include "GroqClient.h"
#include "../exception/VcsException.h"
#include <cstdlib>
#include <cstdio>

namespace {
    const string API_URL = "https://api.groq.com/openai/v1/chat/completions";
    const string MODEL = "openai/gpt-oss-20b";
    const int TIMEOUT_SECONDS = 30;

    string trim(const string& text) {
        size_t begin = text.find_first_not_of(" \t\r\n");

        if (begin == string::npos)
            return "";

        size_t end = text.find_last_not_of(" \t\r\n");

        return text.substr(begin, end - begin + 1);
    }

    string readEnvironment(const string& name) {
        const char* value = getenv(name.c_str());

        if (value == NULL)
            return "";

        return value;
    }

    string jsonEscape(const string& text) {
        string result;

        for (size_t i = 0; i < text.size(); i++) {
            char c = text[i];

            if (c == '"') result += "\\\"";
            else if (c == '\\') result += "\\\\";
            else if (c == '\n') result += "\\n";
            else if (c == '\r') result += "\\r";
            else if (c == '\t') result += "\\t";
            else result += c;
        }

        return result;
    }

    string buildRequestBody(const string& systemPrompt,
        const string& userPrompt
    ) {
        return "{\"model\":\"" + MODEL + "\",\"messages\":["
            "{\"role\":\"system\",\"content\":\"" + jsonEscape(systemPrompt) + "\"},"
            "{\"role\":\"user\",\"content\":\"" + jsonEscape(userPrompt) + "\"}]}";
    }

    string escapeForConfig(const string& text) {
        string result;

        for (size_t i = 0; i < text.size(); i++) {
            if (text[i] == '\\' || text[i] == '"')
                result += '\\';

            result += text[i];
        }

        return result;
    }


    bool parseJsonString(
        const string& json,
        size_t& position,
        string& result
    ) {
        result = "";

        if (position >= json.size() || json[position] != '"')
            return false;

        position++;

        while (position < json.size()) {
            char c = json[position++];

            if (c == '"')
                return true;

            if (c != '\\') {
                result += c;
                continue;
            }

            if (position >= json.size())
                return false;

            char escaped = json[position++];

            if (escaped == '"') result += '"';
            else if (escaped == '\\') result += '\\';
            else if (escaped == '/') result += '/';
            else if (escaped == 'n') result += '\n';
            else if (escaped == 'r') result += '\r';
            else if (escaped == 't') result += '\t';
            else if (escaped == 'b') result += '\b';
            else if (escaped == 'f') result += '\f';
            else if (escaped == 'u') {
                if (position + 4 > json.size())
                    return false;

                result += "\\u";
                result += json.substr(position, 4);
                position += 4;
            }
            else {
                return false;
            }
        }

        return false;
    }

    string extractJsonString(const string& json, const string& key) {
        string search = "\"" + key + "\"";

        size_t position = json.find(search);

        if (position == string::npos)
            return "";

        position += search.size();

        while (position < json.size() && isspace((unsigned char)json[position]))
            position++;

        if (position >= json.size() || json[position] != ':')
            return "";

        position++;

        while (position < json.size() && isspace((unsigned char)json[position]))
            position++;

        string result;

        if (!parseJsonString(json, position, result))
            return "";

        return result;
    }

    string extractAnswer(const string& json) {
        return extractJsonString(json, "content");
    }

    string extractErrorMessage(const string& json) {
        return extractJsonString(json, "message");
    }

    int runCurl(const string& command, string& output) {
        output = "";

        FILE* pipe = _popen(command.c_str(), "r");

        if (pipe == NULL)
            return -1;

        char buffer[512];

        while (fgets(buffer, sizeof(buffer), pipe) != NULL)
            output += buffer;

        return _pclose(pipe);
    }
}

GroqClient::GroqClient(RepositoryStorage& storage)
    : storage(storage) {
}

string GroqClient::readApiKey() {
    string key = trim(readEnvironment("GROQ_API_KEY"));

    if (key.empty())
        throw VcsException("GROQ_API_KEY is not defined.");

    if (key.find('\n') != string::npos ||
        key.find('\r') != string::npos) {
        throw VcsException("GROQ_API_KEY is not valid.");
    }

    return key;
}


string GroqClient::chat(
    const string& systemPrompt,
    const string& userPrompt
) {
    string key = readApiKey();

    string bodyPath = storage.createTempFile(
        "mygit_request_",
        buildRequestBody(systemPrompt, userPrompt)
    );

    string responsePath = storage.createTempFile(
        "mygit_response_",
        ""
    );

    string config =
        "silent\n"
        "url = \"" + API_URL + "\"\n"
        "request = \"POST\"\n"
        "header = \"Content-Type: application/json\"\n"
        "header = \"Authorization: Bearer " + escapeForConfig(key) + "\"\n"
        "data-binary = \"@" + escapeForConfig(bodyPath) + "\"\n"
        "output = \"" + escapeForConfig(responsePath) + "\"\n"
        "write-out = \"%{http_code}\"\n"
        "max-time = " + to_string(TIMEOUT_SECONDS) + "\n";

    string configPath = storage.createTempFile(
        "mygit_config_",
        config
    );

    string commandOutput;

    int exitCode = runCurl(
        "curl -K \"" + configPath + "\"",
        commandOutput
    );

    storage.deleteTempFile(bodyPath);
    storage.deleteTempFile(configPath);

    if (exitCode != 0) {
        storage.deleteTempFile(responsePath);
        throw VcsException(
            "Cannot reach Groq or curl failed. Check your internet connection."
        );
    }

    int status = 0;

    string digits = trim(commandOutput);

    for (size_t i = 0; i < digits.size(); i++) {
        if (digits[i] < '0' || digits[i] > '9')
            break;

        status = status * 10 + (digits[i] - '0');
    }

    string response = storage.readTempFile(responsePath);
    storage.deleteTempFile(responsePath);

    if (status == 401 || status == 403)
        throw VcsException("Groq rejected the API key.");

    if (status == 429)
        throw VcsException("Groq request limit reached. Try again later.");

    if (status >= 500)
        throw VcsException("Groq server error.");

    if (status != 200) {
        string detail = extractErrorMessage(response);

        throw VcsException(
            "Groq request failed (HTTP " +
            to_string(status) + "): " + detail
        );
    }

    string answer = trim(extractAnswer(response));

    if (answer.empty())
        throw VcsException("Groq returned an empty answer.");

    return answer;
}

