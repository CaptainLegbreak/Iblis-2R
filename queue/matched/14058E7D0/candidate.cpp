// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity an empty table and fills it.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>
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
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

struct Hash_140594F00 {};
// The table's part: no elements, eight buckets wanted.
struct Buckets_140594F00
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Buckets_140594F00() : nBuckets(8)
    {
        nSize = 0;
        ppBuckets = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};
struct Component_14058E7D0
{
    Hash_140594F00 tHash;                   // 0x00
    Buckets_140594F00 tBuckets;             // 0x08

    Component_14058E7D0() = default;
    __forceinline void Load(const void* pSource) { sub_000000014058E8C0(pSource); }
    Component_14058E7D0(const Component_14058E7D0& tOther);
    Component_14058E7D0(Component_14058E7D0&& tOther);
    void sub_000000014058E8C0(const void* const& pSource);   // 0x000000014058E8C0
};


// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14058E7D0>
{
public:
    typedef Component_14058E7D0 value_type;
    allocator() {}
    Component_14058E7D0* allocate(size_t n) { return static_cast<Component_14058E7D0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14058E7D0), alignof(Component_14058E7D0))); }
    void deallocate(Component_14058E7D0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> __forceinline Component_14058E7D0* std::vector<Component_14058E7D0>::_Umove(Component_14058E7D0* pFirst, Component_14058E7D0* pLast, Component_14058E7D0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_14058E7D0>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it
template<> template<> __declspec(noalias) Component_14058E7D0* std::vector<Component_14058E7D0>::_Emplace_reallocate<>(Component_14058E7D0* const pWhere);   // 0x0000000140594F00
// iblis: differs the standard library's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14058E7D0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14058E7D0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    template<typename... Args>
    __forceinline Component_14058E7D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity, Args&&... tArgs)
    {
        tInstances.emplace_back();
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};

struct Registry_1405247A0
{
    Storage_14058E7D0& Assure();   // 0x00000001405247A0
};


// 0x000000014058E7D0
void sub_000000014058E7D0(entt::registry& tRegistry, const entt::entity nEntity, void* pUnused, const void* const& pSource)
{
    reinterpret_cast<Registry_1405247A0&>(tRegistry).Assure().Emplace(tRegistry, nEntity).Load(pSource);
}
