// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>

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

struct Element_140852DD0;
Element_140852DD0* sub_0000000140845C60(Element_140852DD0* pThis, Element_140852DD0* pOther);   // 0x0000000140845C60
// The element: 0x2d0 bytes, with its own copy, move and destruction.
struct Element_140852DD0
{
    unsigned long long a[0x5a];

    Element_140852DD0(Element_140852DD0&& tOther) { sub_0000000140845C60(this, &tOther); }
    Element_140852DD0(const Element_140852DD0& tOther);   // 0x0000000140854430
    ~Element_140852DD0();   // 0x0000000140845CF0
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140852DD0>
{
public:
    typedef Element_140852DD0 value_type;
    allocator() {}
    Element_140852DD0* allocate(size_t n) { return static_cast<Element_140852DD0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140852DD0), alignof(Element_140852DD0))); }
    void deallocate(Element_140852DD0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_140852DD0* std::vector<Element_140852DD0>::_Umove(Element_140852DD0* pFirst, Element_140852DD0* pLast, Element_140852DD0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_140852DD0>::_Umove_if_noexcept(Element_140852DD0* pFirst, Element_140852DD0* pLast, Element_140852DD0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_140852DD0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_140852DD0>::_Change_array(Element_140852DD0* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_140852DD0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_140852DD0*& pLast = _Mypair._Myval2._Mylast;
    Element_140852DD0*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
template<> [[noreturn]] void std::vector<Element_140852DD0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140852DD0
template Element_140852DD0* std::vector<Element_140852DD0>::_Emplace_reallocate<Element_140852DD0>(Element_140852DD0* const pWhere, Element_140852DD0&& tValue);
