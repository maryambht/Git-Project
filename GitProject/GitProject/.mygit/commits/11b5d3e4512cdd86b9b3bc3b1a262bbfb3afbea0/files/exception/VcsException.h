#ifndef VCS_EXCEPTION_H
#define VCS_EXCEPTION_H

#include <exception>
#include <string>
using namespace std;

class VcsException : public exception {
private:
    string message;

public:
    VcsException(const string& message) : message(message) {}

    virtual ~VcsException() throw() {}

    virtual const char* what() const throw() {
        return message.c_str();
    }
};

class DataStructureException : public VcsException {
public:
    DataStructureException(const string& message) : VcsException(message) {}
};

#endif