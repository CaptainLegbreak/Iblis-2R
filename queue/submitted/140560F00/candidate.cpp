// EnTT 3.6 (MIT): gives an entity a component with its default values, or puts them back when it has one.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1405B5B50
{
    int aValues[9];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405B5B50>
{
public:
    typedef Element_1405B5B50 value_type;
    allocator() {}
    Element_1405B5B50* allocate(size_t n) { return static_cast<Element_1405B5B50*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Element_1405B5B50), alignof(Element_1405B5B50))); }
    void deallocate(Element_1405B5B50* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_1405B5B50* std::vector<Element_1405B5B50>::_Umove(Element_1405B5B50* pFirst, Element_1405B5B50* pLast, Element_1405B5B50* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_1405B5B50>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// 0x00000001405B5B50
template Element_1405B5B50* std::vector<Element_1405B5B50>::_Emplace_reallocate<Element_1405B5B50>(Element_1405B5B50* const pWhere, Element_1405B5B50&& tValue);

template<> template<> entt::storage_traits<entt::entity, Element_1405B5B50>::storage_type* entt::basic_registry<entt::entity>::assure<Element_1405B5B50>();   // 0x0000000140592F20
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x0000000140560F00
entt::basic_registry<entt::entity>::emplace_or_replace<Element_1405B5B50>(const entt::entity nEntity);
