// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its component, new if it has none.
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
// A chained hash map, empty: eight buckets that aren't there yet.
struct Table_1404E84A0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    Table_1404E84A0() { fMaxLoad = 1.0f; nBuckets = 8; nSize = 0; ppBuckets = nullptr; }
    Table_1404E84A0(Table_1404E84A0&& t) { unsigned long long a = t.nBuckets; float f = t.fMaxLoad; unsigned long long s = t.nSize; void** b = t.ppBuckets; nBuckets = a; fMaxLoad = f; nSize = s; ppBuckets = b; t.nSize = 0; t.ppBuckets = nullptr; }
    Table_1404E84A0& operator=(Table_1404E84A0&&);
    ~Table_1404E84A0() { sub_00000001404D6EC0((Map_1404D6EC0*)this); }
};
struct Component_1404E84A0
{
    Table_1404E84A0 tTable;                 // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404E84A0>
{
public:
    typedef Component_1404E84A0 value_type;
    allocator() {}
    Component_1404E84A0* allocate(size_t n) { return static_cast<Component_1404E84A0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404E84A0), alignof(Component_1404E84A0))); }
    void deallocate(Component_1404E84A0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1404E84A0* std::vector<Component_1404E84A0>::_Emplace_reallocate<Component_1404E84A0>(Component_1404E84A0* const pWhere, Component_1404E84A0&& tValue);   // 0x0000000140547C30
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

template<> template<> entt::storage_traits<entt::entity, Component_1404E84A0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1404E84A0>();   // 0x000000014051FC10
// iblis: differs EnTT's own name for it

// 0x00000001404E84A0
Component_1404E84A0& sub_00000001404E84A0(entt::registry& tRegistry, const entt::entity nEntity)
{
    return tRegistry.get_or_emplace<Component_1404E84A0>(nEntity);
}
