#ifndef LETI_ESOFT_26_27_B6_MEMORYREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREPOSITORY_H

#include <list>
#include <memory>
#include <optional>
#include <type_traits>
#include "domain/repositories/Repository.h"

using namespace std;

template<typename TEntity, typename TEntityId,
        typename = enable_if_t<is_base_of_v<Entity<TEntityId>, TEntity>>,
        typename = enable_if_t<is_base_of_v<EntityId, TEntityId>>>
class MemoryRepository : virtual public Repository<TEntity, TEntityId> {
protected:
    list<shared_ptr<TEntity>> container;

    optional<shared_ptr<TEntity>> findObject(shared_ptr<TEntity> obj) {
        if (!obj) {
            return nullopt;
        }
        for (const shared_ptr<TEntity> &obj2 : container) {
            if (obj2 == obj) {
                return make_optional<shared_ptr<TEntity>>(obj2);
            }
        }
        return nullopt;
    }

public:
    MemoryRepository() = default;
    ~MemoryRepository() override = default;

    Result save(shared_ptr<TEntity> obj) override {
        if (!obj) {
            return Result::NOK(L"Entity object not provided!");
        }
        if (!this->findObject(obj).has_value()) {
            if (!this->getById(obj->getId()).has_value()) {
                this->container.push_back(obj);
                return Result::OK();
            }
            return Result::NOK(L"Trying to add a duplicate entity.");
        }
        // Object is already tracked in memory; in-place update requires no extra action.
        return Result::OK();
    }

    Result remove(shared_ptr<TEntity> obj) override {
        if (!obj) {
            return Result::NOK(L"Entity object not provided!");
        }
        optional<shared_ptr<TEntity>> exists = this->findObject(obj);
        if (exists.has_value()) {
            this->container.remove(obj);
            return Result::OK();
        }
        return Result::NOK(L"Entity not found!");
    }

    list<shared_ptr<TEntity>> getAll() override {
        list<shared_ptr<TEntity>> newList;
        newList.insert(newList.end(), container.begin(), container.end());
        return newList;
    }

    optional<shared_ptr<TEntity>> getById(shared_ptr<TEntityId> id) override {
        if (!id) {
            return nullopt;
        }
        for (const shared_ptr<TEntity> &obj : container) {
            if (obj->hasId(*id)) {
                return make_optional<shared_ptr<TEntity>>(obj);
            }
        }
        return nullopt;
    }

    bool isEmpty() override {
        return this->container.empty();
    }

    long count() override {
        return static_cast<long>(this->container.size());
    }
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREPOSITORY_H
