#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <string>
using namespace std;

struct HttpResponse {
    int status;
    string body;
};

class HttpClient {
public:
    static void useUtf8Console();

    HttpResponse postJson(const string& url, const string& bearerToken,
        const string& body);
};

#endif
