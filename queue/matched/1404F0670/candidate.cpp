// EnTT 3.6 (MIT): adds a component with its default values to an entity and tells the listeners.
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

template<> template<> Record_14054C930* std::vector<Record_14054C930>::_Emplace_reallocate<Record_14054C930>(Record_14054C930* const pWhere, Record_14054C930&& tValue);   // 0x0000000140547210
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Record_14054C930>>> Storage_1404F0670;

// 0x00000001404F0670
Record_14054C930& sub_00000001404F0670(Storage_1404F0670& tStorage, entt::registry& tRegistry, const entt::entity nEntity)
{
    return tStorage.emplace(tRegistry, nEntity);
}
