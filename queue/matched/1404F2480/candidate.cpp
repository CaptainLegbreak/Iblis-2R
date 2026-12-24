// EnTT 3.6 (MIT): gives an entity a component with its default values, or puts them back when it has one.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140547080
{
    int aValues[9];
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_140547080>
{
public:
    typedef Element_140547080 value_type;
    allocator() {}
    Element_140547080* allocate(size_t n) { return static_cast<Element_140547080*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_140547080), alignof(Element_140547080))); }
    void deallocate(Element_140547080* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Element_140547080* std::vector<Element_140547080>::_Umove(Element_140547080* pFirst, Element_140547080* pLast, Element_140547080* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Element_140547080>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// 0x0000000140547080
template Element_140547080* std::vector<Element_140547080>::_Emplace_reallocate<Element_140547080>(Element_140547080* const pWhere, Element_140547080&& tValue);

template<> template<> entt::storage_traits<entt::entity, Element_140547080>::storage_type* entt::basic_registry<entt::entity>::assure<Element_140547080>();   // 0x0000000140524590
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x00000001404F2480
entt::basic_registry<entt::entity>::emplace_or_replace<Element_140547080>(const entt::entity nEntity);
