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

struct Element_1408C1350
{
    int aValues[9];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1408C1350>
{
public:
    typedef Element_1408C1350 value_type;
    allocator() {}
    Element_1408C1350* allocate(size_t n) { return static_cast<Element_1408C1350*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1408C1350), alignof(Element_1408C1350))); }
    void deallocate(Element_1408C1350* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1408C1350* std::vector<Element_1408C1350>::_Umove(Element_1408C1350* pFirst, Element_1408C1350* pLast, Element_1408C1350* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Element_1408C1350>::_Change_array(Element_1408C1350* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408B7A50
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Element_1408C1350>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Element_1408C1350* std::vector<Element_1408C1350>::_Emplace_reallocate<const Element_1408C1350&>(Element_1408C1350* const pWhere, const Element_1408C1350& tValue)
{
    Element_1408C1350*& pFirst = _Mypair._Myval2._Myfirst;
    Element_1408C1350*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Element_1408C1350* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Element_1408C1350>>::construct(_Getal(), pNew + nWhere, std::forward<const Element_1408C1350&>(tValue));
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
// 0x00000001408C1350
std::vector<Element_1408C1350>::emplace_back<const Element_1408C1350&>(const Element_1408C1350& tValue);
