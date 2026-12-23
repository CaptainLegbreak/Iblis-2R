// Microsoft's std::vector<T>::emplace, with the game's allocator: puts an element before the given place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

// The game's allocator object: Allocate is its second function, Free its fifth.
struct Registry_1406DC3E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_1406DC3E0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408382E0
{
    unsigned long long nFirst = 0;   // 0x00
    unsigned long long nSecond = 0;  // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408382E0>
{
public:
    typedef Element_1408382E0 value_type;
    allocator() {}
    Element_1408382E0* allocate(size_t n) { return static_cast<Element_1408382E0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408382E0), alignof(Element_1408382E0))); }
    void deallocate(Element_1408382E0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> [[noreturn]] void std::vector<Element_1408382E0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

template<> __forceinline void std::vector<Element_1408382E0>::_Change_array(Element_1408382E0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1408382E0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408382E0*& pLast = _Mypair._Myval2._Mylast;
    Element_1408382E0*& pEnd = _Mypair._Myval2._Myend;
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
template<> template<> __forceinline Element_1408382E0* std::vector<Element_1408382E0>::_Emplace_reallocate<Element_1408382E0>(Element_1408382E0* const pWhere, Element_1408382E0&& tValue)
{
    Element_1408382E0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408382E0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1408382E0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1408382E0>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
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
// 0x00000001408382E0
std::vector<Element_1408382E0>::iterator std::vector<Element_1408382E0>::emplace<Element_1408382E0>(std::vector<Element_1408382E0>::const_iterator tWhere, Element_1408382E0&& tValue);
