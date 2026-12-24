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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its storage unless the capacity is negative.
struct Inner_1404B0A80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_1404B0A80() { nSize = 0; pData = aBuffer; *pData = 0; nCapacity = 0x800000000000003F; }
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80& operator=(Inner_1404B0A80&& tOther);
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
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
struct Record_14054C930
{
    Inner_1404B0A80 tFirst;      // 0x00
    Inner_1404B0A80 tSecond;     // 0x58
    bool bFlag = true;           // 0xB0
    Optional tValue;             // 0xB1
};

struct Object_1404F26E0;
Object_1404F26E0* sub_00000001404F26E0(Object_1404F26E0* self, Object_1404F26E0* other);   // 0x00000001404F26E0

struct Storage_1404F2220 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Record_14054C930> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50
    entt::sigh<void(entt::registry&, const entt::entity)> tDestruction;    // 0x68
    entt::sigh<void(entt::registry&, const entt::entity)> tUpdate;         // 0x80

    Record_14054C930& Get(const entt::entity nEntity) { return tInstances[index(nEntity)]; }
};
struct Pool_140523940;
struct Registry_140523940
{
    Pool_140523940& Assure();   // 0x0000000140523940
};
typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Record_14054C930>>> Storage_1404F0670;
Record_14054C930& sub_00000001404F0670(Storage_1404F0670& tStorage, entt::registry& tRegistry, const entt::entity nEntity);   // 0x00000001404F0670

static __forceinline Record_14054C930& EmplaceOrReplace(entt::registry& tRegistry, Storage_1404F2220& tStorage, const entt::entity nEntity)
{
    for (int nNone = 0; nNone < 0; ++nNone) {}   // non-original, no code: a loop that never runs; it decides an operand order
    if (tStorage.contains(nEntity))
    {
        Record_14054C930& tRecord = tStorage.Get(nEntity);
        {
            Record_14054C930 tNew{};
            sub_00000001404F26E0(reinterpret_cast<Object_1404F26E0*>(&tRecord), reinterpret_cast<Object_1404F26E0*>(&tNew));
        }
        tStorage.tUpdate.publish(tRegistry, nEntity);
        return tStorage.Get(nEntity);
    }
    return sub_00000001404F0670(reinterpret_cast<Storage_1404F0670&>(tStorage), tRegistry, nEntity);
}

// 0x00000001404F2220
Record_14054C930& sub_00000001404F2220(entt::registry& tRegistry, const entt::entity nEntity)
{
    return EmplaceOrReplace(tRegistry, reinterpret_cast<Storage_1404F2220&>(reinterpret_cast<Registry_140523940&>(tRegistry).Assure()), nEntity);
}
