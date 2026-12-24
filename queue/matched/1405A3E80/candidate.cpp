// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity a copy of a component that counts its owner.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <atomic>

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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Resource_1408DF3D0
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4

    void Release();   // 0x00000001408DF3D0
};
// A counted pointer.
struct CountedRef
{
    Resource_1408DF3D0* p;

    CountedRef(const CountedRef& t) : p(t.p) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
    ~CountedRef() { if (p) p->Release(); }
};
struct Component_1405A3E80
{
    CountedRef tOwner;   // 0x00
    int nFirst;          // 0x08
    int nSecond;         // 0x0C
    int nThird;          // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405A3E80>
{
public:
    typedef Component_1405A3E80 value_type;
    allocator() {}
    Component_1405A3E80* allocate(size_t n) { return static_cast<Component_1405A3E80*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405A3E80), alignof(Component_1405A3E80))); }
    void deallocate(Component_1405A3E80* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_1405A3E80* std::vector<Component_1405A3E80>::_Umove(Component_1405A3E80* pFirst, Component_1405A3E80* pLast, Component_1405A3E80* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405A3E80>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_1405A3E80* std::vector<Component_1405A3E80>::_Emplace_reallocate<Component_1405A3E80>(Component_1405A3E80* const pWhere, Component_1405A3E80&& tValue);   // 0x00000001405A4C40
// iblis: differs the standard library's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405A3E80 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405A3E80> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Component_1405A3E80& Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405A3E80& t)
    {
        tInstances.push_back(Component_1405A3E80(t));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_140173C70
{
    Storage_1405A3E80& sub_0000000140520FF0();   // 0x0000000140520FF0
};

// 0x00000001405A3E80
Component_1405A3E80& sub_00000001405A3E80(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405A3E80& tValue)
{
    Storage_1405A3E80& tPool = reinterpret_cast<Registry_140173C70&>(tRegistry).sub_0000000140520FF0();
    return tPool.Emplace(tRegistry, nEntity, tValue);
}
