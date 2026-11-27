#ifndef LETI_ESOFT_26_27_B6_ENTITYID_H
#define LETI_ESOFT_26_27_B6_ENTITYID_H

#include <string>

using namespace std;

class EntityId {
private:
    wstring value;

protected:
    explicit EntityId(const wstring &value);

    virtual void setValue(const wstring &value);

    virtual bool isValueValid(const wstring &value) = 0;

public:
    virtual ~EntityId() = default;

    const wstring &getValue() const;

    virtual bool operator==(const EntityId &other) const;

    virtual bool operator<(const EntityId &other) const;
};

#endif // LETI_ESOFT_26_27_B6_ENTITYID_H
