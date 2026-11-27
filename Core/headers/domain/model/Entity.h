#ifndef LETI_ESOFT_26_27_B6_ENTITY_H
#define LETI_ESOFT_26_27_B6_ENTITY_H

#include <memory>
#include <stdexcept>
#include <type_traits>
#include "domain/model/EntityId.h"

using namespace std;

template<typename TEntityId, typename = enable_if_t<is_base_of_v<EntityId, TEntityId>>>
class Entity {
protected:
    shared_ptr<TEntityId> id;

    explicit Entity(shared_ptr<TEntityId> id) {
        if (!id || !this->isIdValid(id)) {
            throw invalid_argument("Invalid EntityId.");
        }
        this->id = id;
    }

    virtual void setId(shared_ptr<TEntityId> id) {
        if (!id || !this->isIdValid(id)) {
            throw invalid_argument("Invalid EntityId.");
        }
        this->id = id;
    }

    virtual bool isIdValid(shared_ptr<TEntityId> id) {
        return id != nullptr;
    }

public:
    virtual ~Entity() = default;

    shared_ptr<TEntityId> getId() const {
        return this->id;
    }

    virtual bool hasId(const TEntityId &id) const {
        return (*this->id) == id;
    }

    virtual bool operator==(const Entity &param) const {
        if (&param == this) {
            return true;
        }
        return (*this->id) == (*param.id);
    }

    virtual bool operator<(const Entity &param) const {
        return (*this->id) < (*param.id);
    }
};

#endif // LETI_ESOFT_26_27_B6_ENTITY_H
