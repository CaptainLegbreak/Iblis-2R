// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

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

struct Element_1408C42D0;
Element_1408C42D0* sub_00000001408B70E0(Element_1408C42D0* pThis, Element_1408C42D0* pOther);   // 0x00000001408B70E0
// The element: 0x2d0 bytes, with its own copy, move and destruction.
struct Element_1408C42D0
{
    unsigned long long a[0x5a];

    Element_1408C42D0(Element_1408C42D0&& tOther) { sub_00000001408B70E0(this, &tOther); }
    Element_1408C42D0(const Element_1408C42D0& tOther);   // 0x00000001408C5930
    ~Element_1408C42D0();   // 0x00000001408B7170
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408C42D0>
{
public:
    typedef Element_1408C42D0 value_type;
    allocator() {}
    Element_1408C42D0* allocate(size_t n) { return static_cast<Element_1408C42D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408C42D0), alignof(Element_1408C42D0))); }
    void deallocate(Element_1408C42D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1408C42D0* std::vector<Element_1408C42D0>::_Umove(Element_1408C42D0* pFirst, Element_1408C42D0* pLast, Element_1408C42D0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408C42D0>::_Umove_if_noexcept(Element_1408C42D0* pFirst, Element_1408C42D0* pLast, Element_1408C42D0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1408C42D0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1408C42D0>::_Change_array(Element_1408C42D0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_1408C42D0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408C42D0*& pLast = _Mypair._Myval2._Mylast;
    Element_1408C42D0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_1408C42D0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001408C42D0
template Element_1408C42D0* std::vector<Element_1408C42D0>::_Emplace_reallocate<Element_1408C42D0>(Element_1408C42D0* const pWhere, Element_1408C42D0&& tValue);
