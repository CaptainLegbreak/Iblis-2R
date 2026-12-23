// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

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

// Three transforms and a layer mask (see 0x1405AD6A0, which fills in the defaults).
struct alignas(16) Component_140554000
{
    float aTransforms[3][16];        // 0x00
    unsigned int nMask;              // 0xC0

    Component_140554000();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140554000>
{
public:
    typedef Component_140554000 value_type;
    allocator() {}
    Component_140554000* allocate(size_t n) { return static_cast<Component_140554000*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140554000), alignof(Component_140554000))); }
    void deallocate(Component_140554000* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_140554000* std::vector<Component_140554000>::_Umove(Component_140554000* pFirst, Component_140554000* pLast, Component_140554000* pTo);   // 0x00000001405C0A00
// iblis: differs the standard library's own name for it
template<> template<> void std::allocator_traits<std::allocator<Component_140554000>>::construct<Component_140554000>(std::allocator<Component_140554000>& tAllocator, Component_140554000* const pWhere);   // 0x00000001405AD6A0
// iblis: differs the standard library's own name for it
template<> __forceinline void std::vector<Component_140554000>::_Umove_if_noexcept(Component_140554000* pFirst, Component_140554000* pLast, Component_140554000* pTo) { _Umove(pFirst, pLast, pTo); }
template<> void std::vector<Component_140554000>::_Change_array(Component_140554000* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001405BBA90
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_140554000>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_140554000* std::vector<Component_140554000>::_Emplace_reallocate<>(Component_140554000* const pWhere)
{
    Component_140554000*& pFirst = _Mypair._Myval2._Myfirst;
    Component_140554000*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_140554000* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_140554000>>::construct(_Getal(), pNew + nWhere);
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


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x0000000140554000
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_140554000>>>::emplace<>(entt::registry& tOwner, const entt::entity nEntity);
