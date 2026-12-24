// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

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

struct Element_14084FE50
{
    int aValues[9];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14084FE50>
{
public:
    typedef Element_14084FE50 value_type;
    allocator() {}
    Element_14084FE50* allocate(size_t n) { return static_cast<Element_14084FE50*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14084FE50), alignof(Element_14084FE50))); }
    void deallocate(Element_14084FE50* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14084FE50* std::vector<Element_14084FE50>::_Umove(Element_14084FE50* pFirst, Element_14084FE50* pLast, Element_14084FE50* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Element_14084FE50>::_Change_array(Element_14084FE50* const pNew, const size_t nSize, const size_t nCapacity);   // 0x0000000140846550
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Element_14084FE50>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Element_14084FE50* std::vector<Element_14084FE50>::_Emplace_reallocate<const Element_14084FE50&>(Element_14084FE50* const pWhere, const Element_14084FE50& tValue)
{
    Element_14084FE50*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14084FE50*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_14084FE50* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_14084FE50>>::construct(_Getal(), pNew + nWhere, std::forward<const Element_14084FE50&>(tValue));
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

template decltype(auto)
// 0x000000014084FE50
std::vector<Element_14084FE50>::emplace_back<const Element_14084FE50&>(const Element_14084FE50& tValue);
