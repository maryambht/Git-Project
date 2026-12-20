#include "ChangeType.h"

ChangeType::ChangeType(Type type) : type(type) {}

ChangeType::Type ChangeType::getType() const {
    return type;
}

bool ChangeType::isAdded() const {
    return type == ADDED;
}

bool ChangeType::isModified() const {
    return type == MODIFIED;
}

bool ChangeType::isDeleted() const {
    return type == DELETED;
}