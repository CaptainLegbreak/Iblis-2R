// EnTT 3.6 (MIT): gives an entity a component with its default values, or puts them back when it has one.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its storage unless the capacity is negative.
struct Inner_14051EDB0
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_14051EDB0() { nSize = 0; pData = aBuffer; *pData = 0; nCapacity = 0x800000000000003F; }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0& operator=(Inner_14051EDB0&& tOther);
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Optional
{
    bool bValue;
    bool bSet;

    Optional() : bSet(false) {}
    Optional(Optional&& t)
    {
        bSet = t.bSet;
        if (bSet)
            bValue = t.bValue;
    }
    Optional& operator=(Optional&& t);
    ~Optional() { bSet = false; }
};
struct Record_1405BB400
{
    Inner_14051EDB0 tFirst;      // 0x00
    Inner_14051EDB0 tSecond;     // 0x58
    bool bFlag = true;           // 0xB0
    Optional tValue;             // 0xB1
};

struct Object_140561160;
Object_140561160* sub_0000000140561160(Object_140561160* self, Object_140561160* other);   // 0x0000000140561160

struct Storage_140560CA0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Record_1405BB400> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50
    entt::sigh<void(entt::registry&, const entt::entity)> tDestruction;    // 0x68
    entt::sigh<void(entt::registry&, const entt::entity)> tUpdate;         // 0x80

    Record_1405BB400& Get(const entt::entity nEntity) { return tInstances[index(nEntity)]; }
};
struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& Assure();   // 0x00000001405922D0
};
typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Record_1405BB400>>> Storage_14055EFE0;
Record_1405BB400& sub_000000014055EFE0(Storage_14055EFE0& tStorage, entt::registry& tRegistry, const entt::entity nEntity);   // 0x000000014055EFE0

static __forceinline Record_1405BB400& EmplaceOrReplace(entt::registry& tRegistry, Storage_140560CA0& tStorage, const entt::entity nEntity)
{
    for (int nNone = 0; nNone < 0; ++nNone) {}   // non-original, no code: a loop that never runs; it decides an operand order
    if (tStorage.contains(nEntity))
    {
        Record_1405BB400& tRecord = tStorage.Get(nEntity);
        {
            Record_1405BB400 tNew{};
            sub_0000000140561160(reinterpret_cast<Object_140561160*>(&tRecord), reinterpret_cast<Object_140561160*>(&tNew));
        }
        tStorage.tUpdate.publish(tRegistry, nEntity);
        return tStorage.Get(nEntity);
    }
    return sub_000000014055EFE0(reinterpret_cast<Storage_14055EFE0&>(tStorage), tRegistry, nEntity);
}

// 0x0000000140560CA0
Record_1405BB400& sub_0000000140560CA0(entt::registry& tRegistry, const entt::entity nEntity)
{
    return EmplaceOrReplace(tRegistry, reinterpret_cast<Storage_140560CA0&>(reinterpret_cast<Registry_1405922D0&>(tRegistry).Assure()), nEntity);
}
