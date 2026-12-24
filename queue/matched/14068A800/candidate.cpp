// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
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

struct Component_14068A800
{
    int aValues[2];

    Component_14068A800() = default;
    explicit Component_14068A800(int);
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14068A800>
{
public:
    typedef Component_14068A800 value_type;
    allocator() {}
    Component_14068A800* allocate(size_t n) { return static_cast<Component_14068A800*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14068A800), alignof(Component_14068A800))); }
    void deallocate(Component_14068A800* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_14068A800* std::vector<Component_14068A800>::_Umove(Component_14068A800* pFirst, Component_14068A800* pLast, Component_14068A800* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Component_14068A800>::_Change_array(Component_14068A800* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001406866F0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14068A800>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_14068A800* std::vector<Component_14068A800>::_Emplace_reallocate<const Component_14068A800&>(Component_14068A800* const pWhere, const Component_14068A800& tValue)
{
    Component_14068A800*& pFirst = _Mypair._Myval2._Myfirst;
    Component_14068A800*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_14068A800* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_14068A800>>::construct(_Getal(), pNew + nWhere, std::forward<const Component_14068A800&>(tValue));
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
// 0x000000014068A800
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_14068A800>>>::emplace<const Component_14068A800&>(entt::registry& tOwner, const entt::entity nEntity, const Component_14068A800& tValue);
