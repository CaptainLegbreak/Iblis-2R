// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a component with its default value.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The game's string: short text lives in the object itself; the top bit of the capacity word marks storage it does not own.
struct String_14069E3C0
{
    char* pData;                                 // 0x00
    unsigned long long nSize;                    // 0x08
    unsigned long long nCapacity : 63;            // 0x10
    unsigned long long bNotOwned : 1;
    char aLocal[0x30];                           // 0x18

    String_14069E3C0() { nSize = 0; pData = aLocal; aLocal[0] = 0; nCapacity = 0x2F; bNotOwned = 1; }
    ~String_14069E3C0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct RefCount_0000000140172AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Shared_14069E3C0
{
    void* pObject = nullptr;                     // 0x00
    RefCount_0000000140172AC0* pRep = nullptr;   // 0x08

    ~Shared_14069E3C0()
    {
        RefCount_0000000140172AC0* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nLeft - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

struct Component_14069E3C0
{
    Shared_14069E3C0 tShared;                           // 0x00
    int n10 = 0;                                 // 0x10
    void* p18 = nullptr;                         // 0x18
    int n20 = 0;                                 // 0x20
    String_14069E3C0 tName;                             // 0x28
    float f70 = 0.0f, f74 = 0.0f;                                          // 0x70
    bool b78 = false;                            // 0x78

    Component_14069E3C0() {}
    Component_14069E3C0(Component_14069E3C0&& tOther);   // 0x0000000140172A50
    // iblis: differs the component's own move constructor
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14069E3C0>
{
public:
    typedef Component_14069E3C0 value_type;
    allocator() {}
    Component_14069E3C0* allocate(size_t n) { return static_cast<Component_14069E3C0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14069E3C0), alignof(Component_14069E3C0))); }
    void deallocate(Component_14069E3C0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_14069E3C0* std::vector<Component_14069E3C0>::_Umove(Component_14069E3C0* pFirst, Component_14069E3C0* pLast, Component_14069E3C0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_14069E3C0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> template<> Component_14069E3C0* std::vector<Component_14069E3C0>::_Emplace_reallocate<Component_14069E3C0>(Component_14069E3C0* const pWhere, Component_14069E3C0&& tValue);   // 0x000000014068EFA0
// iblis: differs the standard library's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14069E3C0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14069E3C0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    template<typename... Args>
    __forceinline Component_14069E3C0& Emplace(entt::registry& tRegistry, const entt::entity nEntity, Args&&... tArgs)
    {
        tInstances.push_back(Component_14069E3C0());
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Pool_1401739D0;
struct Registry_1401739D0
{
    Pool_1401739D0& Assure();   // 0x00000001401739D0
};

// 0x000000014069E3C0
Component_14069E3C0& sub_000000014069E3C0(entt::registry& tRegistry, const entt::entity nEntity)
{
    return reinterpret_cast<Storage_14069E3C0&>(reinterpret_cast<Registry_1401739D0&>(tRegistry).Assure()).Emplace(tRegistry, nEntity);
}
