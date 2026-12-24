#ifndef LINECHANGE_H
#define LINECHANGE_H

#include <string>
using namespace std;


class LineChange {
public:
    enum Type {
        UNCHANGED,
        ADDED,
        REMOVED
    };

private:
    Type type;
    string text;

public:
    LineChange();
    LineChange(Type type, const string& text);

    Type getType() const;
    const string& getText() const;
};

#endif
