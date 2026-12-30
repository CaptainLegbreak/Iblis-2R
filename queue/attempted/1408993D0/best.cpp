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

struct Element_140846BE0
{
    int a00[3] = {};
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

struct Element_140846BE0;
struct Vector_140846BE0
{
    void ChangeArray(Element_140846BE0*, unsigned long long, unsigned long long);   // 0x0000000140846BE0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140846BE0>
{
public:
    typedef Element_140846BE0 value_type;
    allocator() {}
    Element_140846BE0* allocate(size_t n) { return static_cast<Element_140846BE0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140846BE0), alignof(Element_140846BE0))); }
    void deallocate(Element_140846BE0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    template<class U, class... A> void construct(U* p, A&&... a) { ::new ((void*)p) U(static_cast<A&&>(a)...); }
    template<class U> void construct2(U* p) { ::new ((void*)p) U; }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_140846BE0* std::vector<Element_140846BE0>::_Umove(Element_140846BE0* pFirst, Element_140846BE0* pLast, Element_140846BE0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_140846BE0>::_Umove_if_noexcept(Element_140846BE0* pFirst, Element_140846BE0* pLast, Element_140846BE0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_140846BE0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_140846BE0>::_Change_array(Element_140846BE0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_140846BE0*)this)->ChangeArray((Element_140846BE0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Element_140846BE0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x00000001408993D0
template<> template<> Element_140846BE0* std::vector<Element_140846BE0>::_Emplace_reallocate<>(Element_140846BE0* const pWhere)
{
    Element_140846BE0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_140846BE0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_140846BE0* const pNew = _Getal().allocate(nNewCapacity);
    Element_140846BE0* const pAt = pNew + nWhere; ::new ((void*)pAt) Element_140846BE0();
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
