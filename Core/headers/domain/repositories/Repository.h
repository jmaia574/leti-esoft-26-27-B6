#ifndef LETI_ESOFT_26_27_B6_REPOSITORY_H
#define LETI_ESOFT_26_27_B6_REPOSITORY_H

#include <list>
#include <memory>
#include <optional>
#include <type_traits>
#include "domain/model/Entity.h"
#include "domain/model/EntityId.h"
#include "domain/shared/Result.h"

using namespace std;

template<typename TEntity, typename TEntityId,
        typename = enable_if_t<is_base_of_v<Entity<TEntityId>, TEntity>>,
        typename = enable_if_t<is_base_of_v<EntityId, TEntityId>>>
class Repository {
public:
    virtual ~Repository() = default;

    virtual Result save(shared_ptr<TEntity> obj) = 0;

    virtual Result remove(shared_ptr<TEntity> obj) = 0;

    virtual list<shared_ptr<TEntity>> getAll() = 0;

    virtual optional<shared_ptr<TEntity>> getById(shared_ptr<TEntityId> id) = 0;

    virtual bool isEmpty() = 0;

    virtual long count() = 0;
};

#endif // LETI_ESOFT_26_27_B6_REPOSITORY_H
