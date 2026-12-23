// std::vector<T>::emplace_back with the game's allocator, its growth inlined.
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

struct Element_1408B81F0
{
    void* a[13];
        Element_1408B81F0() {}
    Element_1408B81F0(const Element_1408B81F0&) = default;

};

struct Element_1408B81F0;
struct Vector_1408B81F0
{
    void ChangeArray(Element_1408B81F0*, unsigned long long, unsigned long long);   // 0x00000001408B81F0
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408B81F0>
{
public:
    typedef Element_1408B81F0 value_type;
    allocator() {}
    Element_1408B81F0* allocate(size_t n) { return static_cast<Element_1408B81F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408B81F0), alignof(Element_1408B81F0))); }
    void deallocate(Element_1408B81F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Element_1408B81F0* std::vector<Element_1408B81F0>::_Umove(Element_1408B81F0* pFirst, Element_1408B81F0* pLast, Element_1408B81F0* pTo) { return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }
template<> __forceinline void std::vector<Element_1408B81F0>::_Umove_if_noexcept(Element_1408B81F0* pFirst, Element_1408B81F0* pLast, Element_1408B81F0* pTo) 
{
    std::_Uninitialized_backout_al<std::allocator<Element_1408B81F0>> tBackout{pTo, _Getal()};
    for (; pFirst != pLast; ++pFirst)
        tBackout._Emplace_back(*pFirst);
    tBackout._Release();
}
template<> __forceinline void std::vector<Element_1408B81F0>::_Change_array(Element_1408B81F0* const pNew, const size_t nSize, const size_t nCapacity) { ((Vector_1408B81F0*)this)->ChangeArray((Element_1408B81F0*)pNew, nSize, nCapacity); }
template<> [[noreturn]] void std::vector<Element_1408B81F0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Element_1408B81F0* std::vector<Element_1408B81F0>::_Emplace_reallocate<const Element_1408B81F0&>(Element_1408B81F0* const pWhere, const Element_1408B81F0& tValue)
{
    Element_1408B81F0*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408B81F0*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1408B81F0* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1408B81F0>>::construct(_Getal(), pNew + nWhere, std::forward<const Element_1408B81F0&>(tValue));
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
// 0x000000014090A750
std::vector<Element_1408B81F0>::emplace_back<const Element_1408B81F0&>(const Element_1408B81F0& tValue);
