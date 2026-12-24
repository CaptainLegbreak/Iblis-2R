// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its transform.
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

struct Component_1404C0110
{
    float fField00 = 1.0f;           // 0x00
    float fField04 = 1.0f;           // 0x04
    float fField08 = 1.0f;           // 0x08
    float fField0C = 0.0f;           // 0x0C
    float fField10 = 1.0f;           // 0x10
    float fField14 = 0.0f;           // 0x14
    float fField18 = 0.0f;           // 0x18
    float fField1C = 1.0f;           // 0x1C
    float fField20 = 0.0f;           // 0x20
    float fField24 = 0.0f;           // 0x24
    bool bField28 = false;           // 0x28
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1404C0110>
{
public:
    typedef Component_1404C0110 value_type;
    allocator() {}
    Component_1404C0110* allocate(size_t n) { return static_cast<Component_1404C0110*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1404C0110), alignof(Component_1404C0110))); }
    void deallocate(Component_1404C0110* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __declspec(noalias) Component_1404C0110* std::vector<Component_1404C0110>::_Emplace_reallocate<>(Component_1404C0110* const pWhere);   // 0x00000001404CD130
// iblis: differs the standard library's own name for it



// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1404C0110 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1404C0110> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_1404C0110& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x00000001404C0110
Component_1404C0110& Storage_1404C0110::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.emplace_back();
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
