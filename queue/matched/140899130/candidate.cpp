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

struct Element_140846CF0
{
    void* a[13];
        Element_140846CF0() {}
    Element_140846CF0(const Element_140846CF0&) = default;

};

struct Element_140846CF0;
struct Vector_140846CF0
{
    void ChangeArray(Element_140846CF0*, unsigned long long, unsigned long long);   // 0x0000000140846CF0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140846CF0>
{
public:
    typedef Element_140846CF0 value_type;
    allocator() {}
    Element_140846CF0* allocate(size_t n) { return static_cast<Element_140846CF0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140846CF0), alignof(Element_140846CF0))); }
    void deallocate(Element_140846CF0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_140846CF0* std::vector<Element_140846CF0>::_Umove(Element_140846CF0* pFirst, Element_140846CF0* pLast, Element_140846CF0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_140846CF0>::_Umove_if_noexcept(Element_140846CF0* pFirst, Element_140846CF0* pLast, Element_140846CF0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_140846CF0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_140846CF0>::_Change_array(Element_140846CF0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_140846CF0*)this)->ChangeArray((Element_140846CF0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Element_140846CF0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Element_140846CF0* std::vector<Element_140846CF0>::_Emplace_reallocate<const Element_140846CF0&>(Element_140846CF0* const pWhere, const Element_140846CF0& tValue)
{
    Element_140846CF0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_140846CF0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_140846CF0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_140846CF0>>::construct(_Getal(), pNew + nWhere, std::forward<const Element_140846CF0&>(tValue));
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
// 0x0000000140899130
std::vector<Element_140846CF0>::emplace_back<const Element_140846CF0&>(const Element_140846CF0& tValue);
