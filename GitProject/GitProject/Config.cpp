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
    const string& getUserName() const {
        return userName;
    }

    const string& getUserEmail() const {
        return userEmail;
    }

    const string& getRemotePath() const {
        return remotePath;
    }

    void registerUser(const string& name, const string& email) {
        userName = name;
        userEmail = email;
    }

    void setRemote(const string& path) {
        remotePath = path;
    }

    bool isRegistered() const {
        return !userName.empty() && !userEmail.empty();
    }

    bool hasRemote() const {
        return !remotePath.empty();
    }
};

#endif