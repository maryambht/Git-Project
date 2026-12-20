
#include "Config.h"

const string& Config::getUserName() const {
    return userName;
}

const string& Config::getUserEmail() const {
    return userEmail;
}

const string& Config::getRemotePath() const {
    return remotePath;
}

void Config::registerUser(const string& name, const string& email) {
    userName = name;
    userEmail = email;
}

void Config::setRemote(const string& path) {
    remotePath = path;
}

bool Config::isRegistered() const {
    return !userName.empty() && !userEmail.empty();
}

bool Config::hasRemote() const {
    return !remotePath.empty();
}

