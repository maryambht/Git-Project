#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif


#include <windows.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#else
#include <curl/curl.h>
#endif

#include <chrono>
#include "HttpClient.h"
#include "../exception/VcsException.h"

static const int TIMEOUT_MS = 30000;
static const char* TIMEOUT_MESSAGE = "the server did not answer within 30 seconds";
static const char* NETWORK_MESSAGE = "network error, check your internet connection";

void HttpClient::useUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

#ifdef _WIN32

namespace {

    struct Handle {
        HINTERNET value;

        Handle(HINTERNET value) : value(value) {}
        ~Handle() {
            if (value != NULL)
                WinHttpCloseHandle(value);
        }
    };

    void check(bool ok) {
        if (!ok)
            throw VcsException(GetLastError() == ERROR_WINHTTP_TIMEOUT
                ? TIMEOUT_MESSAGE : NETWORK_MESSAGE);
    }
}

HttpResponse HttpClient::postJson(const string& url, const string& bearerToken,
    const string& body) {
    // the URL and the key are plain ASCII
    wstring wideUrl(url.begin(), url.end());

    URL_COMPONENTS parts = {};
    wchar_t host[256];
    wchar_t path[1024];
    parts.dwStructSize = sizeof(parts);
    parts.lpszHostName = host;
    parts.dwHostNameLength = 256;
    parts.lpszUrlPath = path;
    parts.dwUrlPathLength = 1024;
    check(WinHttpCrackUrl(wideUrl.c_str(), 0, 0, &parts));

    Handle session(WinHttpOpen(L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    check(session.value != NULL);
    check(WinHttpSetTimeouts(session.value, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS));

    Handle connection(WinHttpConnect(session.value, host, parts.nPort, 0));
    check(connection.value != NULL);

    Handle request(WinHttpOpenRequest(connection.value, L"POST", path, NULL,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
        parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0));
    check(request.value != NULL);


    DWORD responseTimeout = TIMEOUT_MS;
    WinHttpSetOption(request.value, WINHTTP_OPTION_RECEIVE_RESPONSE_TIMEOUT,
        &responseTimeout, sizeof(responseTimeout));

    wstring headers = L"Content-Type: application/json\r\nAccept: application/json\r\nAuthorization: Bearer "
        + wstring(bearerToken.begin(), bearerToken.end()) + L"\r\n";


    auto start = chrono::steady_clock::now();

    check(WinHttpSendRequest(request.value, headers.c_str(), (DWORD)-1L,
        (LPVOID)body.data(), (DWORD)body.size(), (DWORD)body.size(), 0));
    check(WinHttpReceiveResponse(request.value, NULL));

    DWORD status = 0;
    DWORD size = sizeof(status);
    check(WinHttpQueryHeaders(request.value,
        WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX));

    HttpResponse response;
    response.status = (int)status;

    char buffer[4096];
    DWORD read = 0;

    do {
        check(WinHttpReadData(request.value, buffer, sizeof(buffer), &read));
        response.body.append(buffer, read);

        if (chrono::steady_clock::now() - start > chrono::milliseconds(TIMEOUT_MS))
            throw VcsException(TIMEOUT_MESSAGE);
    } while (read > 0);

    return response;
}

#else

static size_t appendBody(char* data, size_t size, size_t count, void* body) {
    static_cast<string*>(body)->append(data, size * count);
    return size * count;
}

HttpResponse HttpClient::postJson(const string& url, const string& bearerToken,
    const string& body) {
    CURL* curl = curl_easy_init();

    if (curl == NULL)
        throw VcsException(NETWORK_MESSAGE);

    curl_slist* headers = curl_slist_append(NULL, "Content-Type: application/json");
    headers = curl_slist_append(headers, ("Authorization: Bearer " + bearerToken).c_str());

    HttpResponse response;
    response.status = 0;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)body.size());
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, (long)TIMEOUT_MS);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, appendBody);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response.body);

    CURLcode code = curl_easy_perform(curl);

    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
    response.status = (int)status;

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (code == CURLE_OPERATION_TIMEDOUT)
        throw VcsException(TIMEOUT_MESSAGE);

    if (code != CURLE_OK)
        throw VcsException(NETWORK_MESSAGE);

    return response;
}

#endif
