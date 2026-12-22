// Microsoft's std::vector<T>::emplace_back, with the game's allocator: adds an element at the end.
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

struct Component_14089DB40
{
    float aValues[10];               // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14089DB40>
{
public:
    typedef Component_14089DB40 value_type;
    allocator() {}
    Component_14089DB40* allocate(size_t n) { return static_cast<Component_14089DB40*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14089DB40), alignof(Component_14089DB40))); }
    void deallocate(Component_14089DB40* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_14089DB40>::_Change_array(Component_14089DB40* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408B7AD0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14089DB40>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The library's own body, written out so that it can be forced inline as in the original.
template<> template<> __forceinline Component_14089DB40* std::vector<Component_14089DB40>::_Emplace_reallocate<Component_14089DB40>(Component_14089DB40* const pWhere, Component_14089DB40&& tValue)
{
    Component_14089DB40*& pFirst = _Mypair._Myval2._Myfirst;
    Component_14089DB40*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_14089DB40* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_14089DB40>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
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
// 0x00000001408C14C0
std::vector<Component_14089DB40>::emplace_back<Component_14089DB40>(Component_14089DB40&& tValue);
