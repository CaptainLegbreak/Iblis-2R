// std::vector<T>::push_back with the game's allocator, its growth inlined.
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

struct Element_14084E560
{
    int aValues[27];
};

// The element loop, called three times and not inlined; its body stands here so that the compiler knows which registers it leaves alone.
// 0x000000014084E560
static __declspec(noinline) Element_14084E560* sub_000000014084E560(const Element_14084E560* pFirst, const Element_14084E560* pLast, Element_14084E560* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14084E560>
{
public:
    typedef Element_14084E560 value_type;
    allocator() {}
    Element_14084E560* allocate(size_t n) { return static_cast<Element_14084E560*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14084E560), alignof(Element_14084E560))); }
    void deallocate(Element_14084E560* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14084E560* std::vector<Element_14084E560>::_Umove(Element_14084E560* pFirst, Element_14084E560* pLast, Element_14084E560* pTo)
{
    return sub_000000014084E560(pFirst, pLast, pTo);
}
template<> __forceinline void std::vector<Element_14084E560>::_Umove_if_noexcept(Element_14084E560* pFirst, Element_14084E560* pLast, Element_14084E560* pTo)
{
    sub_000000014084E560(pFirst, pLast, pTo);
}
template<> void std::vector<Element_14084E560>::_Change_array(Element_14084E560* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408464D0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Element_14084E560>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Element_14084E560* std::vector<Element_14084E560>::_Emplace_reallocate<const Element_14084E560&>(Element_14084E560* const pWhere, const Element_14084E560& tValue)
{
    Element_14084E560*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14084E560*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_14084E560* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_14084E560>>::construct(_Getal(), pNew + nWhere, std::forward<const Element_14084E560&>(tValue));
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


// 0x000000014084FCA0
void sub_000000014084FCA0(std::vector<Element_14084E560>& tVector, const Element_14084E560& tValue)
{
    tVector.push_back(tValue);
}
