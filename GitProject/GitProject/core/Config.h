
#ifndef CONFIG_H
#define CONFIG_H

#include <string>
using namespace std;

class Config {
private:
    string userName;
    string userEmail;
    string remotePath;

public:
    const string& getUserName() const;
    const string& getUserEmail() const;
    const string& getRemotePath() const;

    void registerUser(const string& name, const string& email);
    void setRemote(const string& path);

    bool isRegistered() const;
    bool hasRemote() const;
};

#endif
