// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity an empty table and fills it.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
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
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

struct Hash_140603DD0 {};
// The table's part: no elements, eight buckets wanted.
struct Buckets_140603DD0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Buckets_140603DD0() : nBuckets(8)
    {
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};
struct Component_1405FD630
{
    Hash_140603DD0 tHash;                   // 0x00
    Buckets_140603DD0 tBuckets;             // 0x08

    Component_1405FD630() = default;
    __forceinline void Load(const void* pSource) { sub_00000001405FD720(pSource); }
    Component_1405FD630(const Component_1405FD630& tOther);
    Component_1405FD630(Component_1405FD630&& tOther);
    void sub_00000001405FD720(const void* const& pSource);   // 0x00000001405FD720
};


// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405FD630>
{
public:
    typedef Component_1405FD630 value_type;
    allocator() {}
    Component_1405FD630* allocate(size_t n) { return static_cast<Component_1405FD630*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1405FD630), alignof(Component_1405FD630))); }
    void deallocate(Component_1405FD630* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_1405FD630* std::vector<Component_1405FD630>::_Umove(Component_1405FD630* pFirst, Component_1405FD630* pLast, Component_1405FD630* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405FD630>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_1405FD630* std::vector<Component_1405FD630>::_Emplace_reallocate<>(Component_1405FD630* const pWhere);   // 0x0000000140603DD0
// iblis: differs the standard library's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405FD630 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405FD630> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    template<typename... Args>
    __forceinline Component_1405FD630& Emplace(entt::registry& tRegistry, const entt::entity nEntity, Args&&... tArgs)
    {
        tInstances.emplace_back();
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_140593130
{
    Storage_1405FD630& Assure();   // 0x0000000140593130
};


// 0x00000001405FD630
void sub_00000001405FD630(entt::registry& tRegistry, const entt::entity nEntity, void* pUnused, const void* const& pSource)
{
    reinterpret_cast<Registry_140593130&>(tRegistry).Assure().Emplace(tRegistry, nEntity).Load(pSource);
}
