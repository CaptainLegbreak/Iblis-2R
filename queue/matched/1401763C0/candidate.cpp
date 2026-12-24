// Microsoft's std::vector<T>::emplace, with the game's allocator: puts an element before the given place.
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

struct Element_1401763C0
{
    unsigned long long nFirst = 0;   // 0x00
    unsigned long long nSecond = 0;  // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1401763C0>
{
public:
    typedef Element_1401763C0 value_type;
    allocator() {}
    Element_1401763C0* allocate(size_t n) { return static_cast<Element_1401763C0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1401763C0), alignof(Element_1401763C0))); }
    void deallocate(Element_1401763C0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> [[noreturn]] void std::vector<Element_1401763C0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

template<> __forceinline void std::vector<Element_1401763C0>::_Change_array(Element_1401763C0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1401763C0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1401763C0*& pLast = _Mypair._Myval2._Mylast;
    Element_1401763C0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_t>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}

// The library's own body, written out so that it can be forced inline as in the original.
template<> template<> __forceinline Element_1401763C0* std::vector<Element_1401763C0>::_Emplace_reallocate<Element_1401763C0>(Element_1401763C0* const pWhere, Element_1401763C0&& tValue)
{
    Element_1401763C0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1401763C0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1401763C0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1401763C0>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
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

template
// 0x00000001401763C0
std::vector<Element_1401763C0>::iterator std::vector<Element_1401763C0>::emplace<Element_1401763C0>(std::vector<Element_1401763C0>::const_iterator tWhere, Element_1401763C0&& tValue);
