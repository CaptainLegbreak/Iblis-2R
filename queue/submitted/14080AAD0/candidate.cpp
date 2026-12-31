// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <cstring>
#include <intrin.h>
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_140548770 { char aData[0x98]; };
void sub_0000000140548770(Element_140548770* pBegin, Element_140548770* pEnd);   // 0x0000000140548770
struct Array_140534510;
Array_140534510* sub_0000000140534510(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534510
void sub_0000000140534D10(Array_140534510* pArray, Array_140534510* pOther);   // 0x0000000140534D10

struct Array_14080AAD0
{
    Element_140548770* pData= nullptr;     // 0x00
    unsigned long long nCount= 0;                   // 0x08
    unsigned long long nCapacity : 63; unsigned long long bLocal : 1;

    Array_14080AAD0() { nCapacity = 0; bLocal = 0; }
    Array_14080AAD0(Array_14080AAD0&& t) : Array_14080AAD0() { sub_0000000140534D10(reinterpret_cast<Array_140534510*>(this), reinterpret_cast<Array_140534510*>(&t)); }
    Array_14080AAD0& operator=(Array_14080AAD0&& t)
    {
        sub_0000000140534510(reinterpret_cast<Array_140534510*>(this), reinterpret_cast<Array_140534510*>(&t));
        return *this;
    }
    ~Array_14080AAD0()
    {
        Element_140548770* const p = pData;
        sub_0000000140548770(p, p + nCount);
        if (!bLocal && p)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(p);
    }
};
struct Component_14080AAD0
{
    Array_14080AAD0 tFirst;                 // 0x00
    Array_14080AAD0 tSecond;                // 0x18
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14080AAD0>
{
public:
    typedef Component_14080AAD0 value_type;
    allocator() {}
    Component_14080AAD0* allocate(size_t n) { return static_cast<Component_14080AAD0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14080AAD0), alignof(Component_14080AAD0))); }
    void deallocate(Component_14080AAD0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14080AAD0* std::vector<Component_14080AAD0>::_Emplace_reallocate<const Component_14080AAD0&>(Component_14080AAD0* const pWhere, const Component_14080AAD0& tValue);   // 0x000000014084E250
// iblis: differs the standard library's own name for it
template<> template<> __forceinline Component_14080AAD0* std::vector<Component_14080AAD0>::_Emplace_reallocate<Component_14080AAD0>(Component_14080AAD0* const pWhere, Component_14080AAD0&& tValue)
{
    return _Emplace_reallocate<const Component_14080AAD0&>(pWhere, tValue);
}

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

typedef entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_14080AAD0>>> Storage_14080AAD0;
template<> template<> entt::storage_traits<entt::entity, Component_14080AAD0>::storage_type* entt::registry::assure<Component_14080AAD0>();   // 0x0000000140539530
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x000000014080AAD0
entt::registry::emplace_or_replace<Component_14080AAD0>(const entt::entity nEntity);
