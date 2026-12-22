#ifndef CHANGETYPE_H
#define CHANGETYPE_H

class ChangeType {
public:
    enum Type {
        ADDED,
        MODIFIED,
        DELETED
    };

private:
    Type type;

public:
    ChangeType(Type type = ADDED);

    Type getType() const;

    bool isAdded() const;
    bool isModified() const;
    bool isDeleted() const;
};

#endif