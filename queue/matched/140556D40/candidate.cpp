// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its component, new if it has none.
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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
// A chained hash map, empty: eight buckets that aren't there yet.
struct Table_140556D40
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    Table_140556D40() { fMaxLoad = 1.0f; nBuckets = 8; nSize = 0; ppBuckets = nullptr; }
    Table_140556D40(Table_140556D40&& t) { unsigned long long a = t.nBuckets; float f = t.fMaxLoad; unsigned long long s = t.nSize; void** b = t.ppBuckets; nBuckets = a; fMaxLoad = f; nSize = s; ppBuckets = b; t.nSize = 0; t.ppBuckets = nullptr; }
    Table_140556D40& operator=(Table_140556D40&&);
    ~Table_140556D40() { sub_0000000140545710((Map_140545710*)this); }
};
struct Component_140556D40
{
    Table_140556D40 tTable;                 // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140556D40>
{
public:
    typedef Component_140556D40 value_type;
    allocator() {}
    Component_140556D40* allocate(size_t n) { return static_cast<Component_140556D40*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140556D40), alignof(Component_140556D40))); }
    void deallocate(Component_140556D40* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_140556D40* std::vector<Component_140556D40>::_Emplace_reallocate<Component_140556D40>(Component_140556D40* const pWhere, Component_140556D40&& tValue);   // 0x00000001405B6700
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

template<> template<> entt::storage_traits<entt::entity, Component_140556D40>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140556D40>();   // 0x000000014058E5E0
// iblis: differs EnTT's own name for it

// 0x0000000140556D40
Component_140556D40& sub_0000000140556D40(entt::registry& tRegistry, const entt::entity nEntity)
{
    return tRegistry.get_or_emplace<Component_140556D40>(nEntity);
}
