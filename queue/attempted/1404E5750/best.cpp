// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

// Three transforms and a layer mask (see 0x14053ED70, which fills in the defaults).
struct alignas(16) Component_1404E5750
{
    float aTransforms[3][16];        // 0x00
    unsigned int nMask;              // 0xC0

    Component_1404E5750();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404E5750>
{
public:
    typedef Component_1404E5750 value_type;
    allocator() {}
    Component_1404E5750* allocate(size_t n) { return static_cast<Component_1404E5750*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404E5750), alignof(Component_1404E5750))); }
    void deallocate(Component_1404E5750* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_1404E5750* std::vector<Component_1404E5750>::_Umove(Component_1404E5750* pFirst, Component_1404E5750* pLast, Component_1404E5750* pTo);   // 0x0000000140551F90
// iblis: differs the standard library's own name for it
template<> template<> void std::allocator_traits<std::allocator<Component_1404E5750>>::construct<Component_1404E5750>(std::allocator<Component_1404E5750>& tAllocator, Component_1404E5750* const pWhere);   // 0x000000014053ED70
// iblis: differs the standard library's own name for it
template<> __forceinline void std::vector<Component_1404E5750>::_Umove_if_noexcept(Component_1404E5750* pFirst, Component_1404E5750* pLast, Component_1404E5750* pTo) { _Umove(pFirst, pLast, pTo); }
template<> void std::vector<Component_1404E5750>::_Change_array(Component_1404E5750* const pNew, const size_t nSize, const size_t nCapacity);   // 0x000000014054CFC0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_1404E5750>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_1404E5750* std::vector<Component_1404E5750>::_Emplace_reallocate<>(Component_1404E5750* const pWhere)
{
    Component_1404E5750*& pFirst = _Mypair._Myval2._Myfirst;
    Component_1404E5750*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_1404E5750* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_1404E5750>>::construct(_Getal(), pNew + nWhere);
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x00000001404E5750
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_1404E5750>>>::emplace<>(entt::registry& tOwner, const entt::entity nEntity);
