// EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set.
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

struct Component_140847E20
{
    unsigned char nValue = 0xFF;
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140847E20>
{
public:
    typedef Component_140847E20 value_type;
    allocator() {}
    Component_140847E20* allocate(size_t n) { return static_cast<Component_140847E20*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140847E20), alignof(Component_140847E20))); }
    void deallocate(Component_140847E20* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140847E20* std::vector<Component_140847E20>::_Umove(Component_140847E20* pFirst, Component_140847E20* pLast, Component_140847E20* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> __forceinline void std::vector<Component_140847E20>::_Change_array(Component_140847E20* const pNew, const size_t nSize, const size_t nCapacity)
{
    auto& rData = _Mypair._Myval2;
    if (rData._Myfirst)
    {
        _Destroy(rData._Myfirst, rData._Mylast);
        _Getal().deallocate(rData._Myfirst, static_cast<size_type>(rData._Myend - rData._Myfirst));
    }
    rData._Myfirst = pNew;
    rData._Mylast = pNew + nSize;
    rData._Myend = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Component_140847E20>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_140847E20* std::vector<Component_140847E20>::_Emplace_reallocate<Component_140847E20>(Component_140847E20* const pWhere, Component_140847E20&& tValue)
{
    Component_140847E20*& pFirst = _Mypair._Myval2._Myfirst;
    Component_140847E20*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_140847E20* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_140847E20>>::construct(_Getal(), pNew + nWhere, std::forward<Component_140847E20>(tValue));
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

template Component_140847E20&
// 0x0000000140847E20
entt::basic_storage<entt::entity, Component_140847E20>::emplace<>(const entt::entity nEntity);
