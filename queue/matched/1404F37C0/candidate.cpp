// iblis: std:c++17
// Whether an object may take an action: false when one of the rules on its entity forbids the action's kind and code.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

enum class Entity : unsigned int {};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Object_1404F37C0
{
    char ab0000[0xA8];
    Entity nEntity;                         // 0xA8
};

struct SharedPtr_1404F37C0
{
    Object_1404F37C0* pObject;              // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline ~SharedPtr_1404F37C0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Source_14058F360
{
    char ab0000[4];
    int nId;                    // 0x04
};

struct Event_14058F360
{
    char ab0000[0x20];
    Source_14058F360* pSource;  // 0x20
    char ab0028[8];
    unsigned long long nTime;   // 0x30
    char ab0038[0xD0 - 0x38];
};

struct Component_1404ED7A0
{
    char aData[0xD8];
};

struct Registry_140524E90;
struct Rule_14058F360
{
    char ab0000[0xB4];
    int nEnabled;               // 0xB4
    int nMinAgeA;               // 0xB8
    char ab00BC[8];
    int nBlockedId;             // 0xC4
    char ab00C8[0xD8 - 0xC8];

    bool sub_000000014058F360(const Event_14058F360* pEvent, Registry_140524E90* pRegistry, Entity nEntity);   // 0x000000014058F360
};

using Storage_1404F37C0 = entt::basic_storage<Entity, Event_14058F360>;
struct Pool_1404F37C0
{
    char ab0000[0x20];
    Storage_1404F37C0* pPool;               // 0x20
};
struct Pools_1404F37C0
{
    Pool_1404F37C0* pBegin;                 // 0x00
    Pool_1404F37C0* pEnd;                   // 0x08

    unsigned long long size() const { return pEnd - pBegin; }
};
int sub_00000001401747E0();   // 0x00000001401747E0

struct Pool_140512370;
struct Registry_140512370
{
    Pool_140512370& Assure();   // 0x0000000140512370
};
struct Registry_140520BD0;
Component_1404ED7A0* sub_00000001404ED7A0(Registry_140520BD0* pRegistry, Entity nEntity);   // 0x00000001404ED7A0

__forceinline bool Has(Pools_1404F37C0* pPools, Entity nEntity)
{
    const unsigned int nType = sub_00000001401747E0();
    const Storage_1404F37C0* pPool = nType < pPools->size() ? pPools->pBegin[nType].pPool : nullptr;
    return pPool && pPool->contains(nEntity);
}

__forceinline Event_14058F360* TryGetEvent(Registry_140512370* pRegistry, Entity nEntity)
{
    Storage_1404F37C0* pPool = (Storage_1404F37C0*)&pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}

// Whether the entity's own rule forbids the action: by age, or because the event comes from the blocked source.
__forceinline bool RuleBlocks(Rule_14058F360* pRule, Event_14058F360* pEvent, Registry_140512370* pRegistry, Entity nEntity, int nKind, int nCode)
{
    if (((nKind == 0 && nCode == 3) || (nKind == 1 && nCode == 15))) { if (pRule->sub_000000014058F360(pEvent, (Registry_140524E90*)pRegistry, nEntity)) return true; }
    else if (((nKind == 0 && (nCode == 1 || nCode == 5)) || (nKind == 1 && nCode == 1))) { if (pRule->nMinAgeA != -1 && (pEvent->pSource ? pEvent->pSource->nId : -1) == pRule->nBlockedId) return true; }
    return false;
}
struct Checker_1404F37C0
{
    bool sub_00000001404F37C0(SharedPtr_1404F37C0 pObject, void* pUnused, Registry_140512370* pRegistry, int nKind, int nCode);
};

// 0x00000001404F37C0
bool Checker_1404F37C0::sub_00000001404F37C0(SharedPtr_1404F37C0 pObject, void* pUnused, Registry_140512370* pRegistry, int nKind, int nCode)
{
    const Entity nEntity = pObject.pObject->nEntity;
    if (Has((Pools_1404F37C0*)pRegistry, nEntity))
    {
        if (Event_14058F360* pEvent = TryGetEvent(pRegistry, nEntity))
        {
            Rule_14058F360* pRule = (Rule_14058F360*)sub_00000001404ED7A0((Registry_140520BD0*)pRegistry, nEntity);
            if (pRule && RuleBlocks(pRule, pEvent, pRegistry, nEntity, nKind, nCode))
                return false;
            if ((nKind == 0 && (nCode == 1 || nCode == 5 || nCode == 17)) || (nKind == 1 && (nCode == 1 || nCode == 12)))
                return false;
            if (nKind == 2 && (nCode == 0 || nCode == 2))
                return false;
        }
    }
    return true;
}
