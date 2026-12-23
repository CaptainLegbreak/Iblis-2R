// EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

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

struct Component_1405F6B30
{
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
    void* p10 = nullptr;
    bool b18 = false;
    bool b19 = false;
    bool b1A = false;
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405F6B30>
{
public:
    typedef Component_1405F6B30 value_type;
    allocator() {}
    Component_1405F6B30* allocate(size_t n) { return static_cast<Component_1405F6B30*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1405F6B30), alignof(Component_1405F6B30))); }
    void deallocate(Component_1405F6B30* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1405F6B30* std::vector<Component_1405F6B30>::_Umove(Component_1405F6B30* pFirst, Component_1405F6B30* pLast, Component_1405F6B30* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> void std::vector<Component_1405F6B30>::_Change_array(Component_1405F6B30* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001405F79D0
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_1405F6B30>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// The growth is inlined in the original; the compiler's own choice here is a call.
template<> template<> __forceinline Component_1405F6B30* std::vector<Component_1405F6B30>::_Emplace_reallocate<Component_1405F6B30>(Component_1405F6B30* const pWhere, Component_1405F6B30&& tValue)
{
    Component_1405F6B30*& pFirst = _Mypair._Myval2._Myfirst;
    Component_1405F6B30*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_1405F6B30* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_1405F6B30>>::construct(_Getal(), pNew + nWhere, std::forward<Component_1405F6B30>(tValue));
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


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template Component_1405F6B30&
// 0x00000001405F6B30
entt::basic_storage<entt::entity, Component_1405F6B30>::emplace<>(const entt::entity nEntity);
