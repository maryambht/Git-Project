#ifndef IREPOSITORY_STORAGE_H
#define IREPOSITORY_STORAGE_H

#include "../core/Repository.h"

class IRepositoryStorage {
public:
    virtual ~IRepositoryStorage() {}

    virtual bool repositoryExists() = 0;

    virtual void createLayout() = 0;

    virtual void save(Repository& repository) = 0;

    virtual void load(Repository& repository) = 0;
};

#endif