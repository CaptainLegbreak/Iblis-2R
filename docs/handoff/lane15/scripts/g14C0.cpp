// Microsoft's std::vector<T>::emplace_back, with the game's allocator: adds an element at the end.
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

struct Component_14082C740
{
    float aValues[10];               // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14082C740>
{
public:
    typedef Component_14082C740 value_type;
    allocator() {}
    Component_14082C740* allocate(size_t n) { return static_cast<Component_14082C740*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14082C740), alignof(Component_14082C740))); }
    void deallocate(Component_14082C740* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_14082C740>::_Change_array(Component_14082C740* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408465D0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14082C740>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// The library's own body, written out so that it can be forced inline as in the original.
template<> template<> __forceinline Component_14082C740* std::vector<Component_14082C740>::_Emplace_reallocate<Component_14082C740>(Component_14082C740* const pWhere, Component_14082C740&& tValue)
{
    Component_14082C740*& pFirst = _Mypair._Myval2._Myfirst;
    Component_14082C740*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_14082C740* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_14082C740>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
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
// 0x000000014084FFC0
std::vector<Component_14082C740>::emplace_back<Component_14082C740>(Component_14082C740&& tValue);
