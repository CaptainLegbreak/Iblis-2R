// Microsoft's std::vector<T>::emplace_back, with the game's allocator: adds an element at the end.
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

struct Element_14052E510
{
    float fValue = 0.0f;
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_14052E510>
{
public:
    typedef Element_14052E510 value_type;
    allocator() {}
    Element_14052E510* allocate(size_t n) { return static_cast<Element_14052E510*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_14052E510), alignof(Element_14052E510))); }
    void deallocate(Element_14052E510* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> [[noreturn]] void std::vector<Element_14052E510>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_14052E510* std::vector<Element_14052E510>::_Umove(Element_14052E510* pFirst, Element_14052E510* pLast, Element_14052E510* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> __forceinline void std::vector<Element_14052E510>::_Change_array(Element_14052E510* const pNew, const size_t nSize, const size_t nCapacity)
{
    Element_14052E510*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14052E510*& pLast = _Mypair._Myval2._Mylast;
    Element_14052E510*& pEnd = _Mypair._Myval2._Myend;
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
template<> template<> __forceinline Element_14052E510* std::vector<Element_14052E510>::_Emplace_reallocate<Element_14052E510>(Element_14052E510* const pWhere, Element_14052E510&& tValue)
{
    Element_14052E510*& pFirst = _Mypair._Myval2._Myfirst;
    Element_14052E510*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_14052E510* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_14052E510>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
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
// 0x000000014052E510
std::vector<Element_14052E510>::emplace_back<Element_14052E510>(Element_14052E510&& tValue);
