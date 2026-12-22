// iblis: std:c++17
// Whether an object may take an action: false when one of the rules on its entity forbids the action's kind and code.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

enum class Entity : unsigned int {};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Object_140562220
{
    char ab0000[0xA8];
    Entity nEntity;                         // 0xA8
};

struct SharedPtr_140562220
{
    Object_140562220* pObject;              // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline ~SharedPtr_140562220()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Source_1405FE200
{
    char ab0000[4];
    int nId;                    // 0x04
};

struct Event_1405FE200
{
    char ab0000[0x20];
    Source_1405FE200* pSource;  // 0x20
    char ab0028[8];
    unsigned long long nTime;   // 0x30
    char ab0038[0xD0 - 0x38];
};

struct Component_14055C0F0
{
    char aData[0xD8];
};

struct Registry_140593820;
struct Rule_1405FE200
{
    char ab0000[0xB4];
    int nEnabled;               // 0xB4
    int nMinAgeA;               // 0xB8
    char ab00BC[8];
    int nBlockedId;             // 0xC4
    char ab00C8[0xD8 - 0xC8];

    bool sub_00000001405FE200(const Event_1405FE200* pEvent, Registry_140593820* pRegistry, Entity nEntity);   // 0x00000001405FE200
};

using Storage_140562220 = entt::basic_storage<Entity, Event_1405FE200>;
struct Pool_140562220
{
    char ab0000[0x20];
    Storage_140562220* pPool;               // 0x20
};
struct Pools_140562220
{
    Pool_140562220* pBegin;                 // 0x00
    Pool_140562220* pEnd;                   // 0x08

    unsigned long long size() const { return pEnd - pBegin; }
};
int sub_00000001401B2130();   // 0x00000001401B2130

struct Pool_140580D80;
struct Registry_140580D80
{
    Pool_140580D80& Assure();   // 0x0000000140580D80
};
struct Registry_14058F5A0;
Component_14055C0F0* sub_000000014055C0F0(Registry_14058F5A0* pRegistry, Entity nEntity);   // 0x000000014055C0F0

__forceinline bool Has(Pools_140562220* pPools, Entity nEntity)
{
    const unsigned int nType = sub_00000001401B2130();
    const Storage_140562220* pPool = nType < pPools->size() ? pPools->pBegin[nType].pPool : nullptr;
    return pPool && pPool->contains(nEntity);
}

__forceinline Event_1405FE200* TryGetEvent(Registry_140580D80* pRegistry, Entity nEntity)
{
    Storage_140562220* pPool = (Storage_140562220*)&pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}

// Whether the entity's own rule forbids the action: by age, or because the event comes from the blocked source.
__forceinline bool RuleBlocks(Rule_1405FE200* pRule, Event_1405FE200* pEvent, Registry_140580D80* pRegistry, Entity nEntity, int nKind, int nCode)
{
    if (((nKind == 0 && nCode == 3) || (nKind == 1 && nCode == 15))) { if (pRule->sub_00000001405FE200(pEvent, (Registry_140593820*)pRegistry, nEntity)) return true; }
    else if (((nKind == 0 && (nCode == 1 || nCode == 5)) || (nKind == 1 && nCode == 1))) { if (pRule->nMinAgeA != -1 && (pEvent->pSource ? pEvent->pSource->nId : -1) == pRule->nBlockedId) return true; }
    return false;
}
struct Checker_140562220
{
    bool sub_0000000140562220(SharedPtr_140562220 pObject, void* pUnused, Registry_140580D80* pRegistry, int nKind, int nCode);
};

// 0x0000000140562220
bool Checker_140562220::sub_0000000140562220(SharedPtr_140562220 pObject, void* pUnused, Registry_140580D80* pRegistry, int nKind, int nCode)
{
    const Entity nEntity = pObject.pObject->nEntity;
    if (Has((Pools_140562220*)pRegistry, nEntity))
    {
        if (Event_1405FE200* pEvent = TryGetEvent(pRegistry, nEntity))
        {
            Rule_1405FE200* pRule = (Rule_1405FE200*)sub_000000014055C0F0((Registry_14058F5A0*)pRegistry, nEntity);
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
