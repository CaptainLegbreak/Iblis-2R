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

struct Element_1408B80E0
{
    int n00 = 0;
    int n04 = 0;
    int n08 = 0;
    float f0C = 191.0f;
    float f10 = 191.0f;
    float f14 = 191.0f;
    float f18 = 191.0f;
    float f1C = 1.0f;
    float f20 = 4.0f;
    int n24 = -1;
    int n28 = -1;
    int n2C = 0;
    unsigned int nEntity = 0xFFFFF;    // 0x30
    int n34 = 1;
};

struct Element_1408B80E0;
struct Vector_1408B80E0
{
    void ChangeArray(Element_1408B80E0*, unsigned long long, unsigned long long);   // 0x00000001408B80E0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408B80E0>
{
public:
    typedef Element_1408B80E0 value_type;
    allocator() {}
    Element_1408B80E0* allocate(size_t n) { return static_cast<Element_1408B80E0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408B80E0), alignof(Element_1408B80E0))); }
    void deallocate(Element_1408B80E0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1408B80E0* std::vector<Element_1408B80E0>::_Umove(Element_1408B80E0* pFirst, Element_1408B80E0* pLast, Element_1408B80E0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408B80E0>::_Umove_if_noexcept(Element_1408B80E0* pFirst, Element_1408B80E0* pLast, Element_1408B80E0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1408B80E0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1408B80E0>::_Change_array(Element_1408B80E0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1408B80E0*)this)->ChangeArray((Element_1408B80E0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Element_1408B80E0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x000000014090A9F0
template<> template<> Element_1408B80E0* std::vector<Element_1408B80E0>::_Emplace_reallocate<>(Element_1408B80E0* const pWhere)
{
    Element_1408B80E0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408B80E0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1408B80E0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1408B80E0>>::construct(_Getal(), pNew + nWhere);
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
