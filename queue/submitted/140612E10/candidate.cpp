// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a copy of a component that counts its owner.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <atomic>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Resource_140950CC0
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4

    void Release();   // 0x0000000140950CC0
};
// A counted pointer.
struct CountedRef
{
    Resource_140950CC0* p;

    CountedRef(const CountedRef& t) : p(t.p) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
    ~CountedRef() { if (p) p->Release(); }
};
struct Component_140612E10
{
    CountedRef tOwner;   // 0x00
    int nFirst;          // 0x08
    int nSecond;         // 0x0C
    int nThird;          // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140612E10>
{
public:
    typedef Component_140612E10 value_type;
    allocator() {}
    Component_140612E10* allocate(size_t n) { return static_cast<Component_140612E10*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140612E10), alignof(Component_140612E10))); }
    void deallocate(Component_140612E10* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_140612E10* std::vector<Component_140612E10>::_Umove(Component_140612E10* pFirst, Component_140612E10* pLast, Component_140612E10* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140612E10>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_140612E10* std::vector<Component_140612E10>::_Emplace_reallocate<Component_140612E10>(Component_140612E10* const pWhere, Component_140612E10&& tValue);   // 0x0000000140613C30
// iblis: differs the standard library's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140612E10 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140612E10> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Component_140612E10& Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140612E10& t)
    {
        tInstances.push_back(Component_140612E10(t));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_1401B15C0
{
    Storage_140612E10& sub_000000014058F9C0();   // 0x000000014058F9C0
};

// 0x0000000140612E10
Component_140612E10& sub_0000000140612E10(entt::registry& tRegistry, const entt::entity nEntity, const Component_140612E10& tValue)
{
    Storage_140612E10& tPool = reinterpret_cast<Registry_1401B15C0&>(tRegistry).sub_000000014058F9C0();
    return tPool.Emplace(tRegistry, nEntity, tValue);
}
