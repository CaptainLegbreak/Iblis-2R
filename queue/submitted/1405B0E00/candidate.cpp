// EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <intrin.h>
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

#include <xmmintrin.h>
typedef __m128 Vec4_1405B0E00;
extern const __m128 g_0000000141576D10;   // 0x0000000141576D10
extern const __m128 g_0000000141576D50;   // 0x0000000141576D50
struct Resource_1405D3C30 { void Release(); };   // 0x00000001405D3C30
struct Ref_1405B0E00
{
    Resource_1405D3C30* p;

    Ref_1405B0E00() : p(nullptr) {} 
    Ref_1405B0E00(Ref_1405B0E00&& t) : p(t.p) { t.p = nullptr; }
    Ref_1405B0E00& operator=(Ref_1405B0E00&&);
    ~Ref_1405B0E00() { if (p) p->Release(); }
};




struct Body_1405B0E00
{
    Vec4_1405B0E00 v10 = { 0.0f, -10.0f, 0.0f, 0.0f };   // 0x10
    Vec4_1405B0E00 v20 = g_0000000141576D50;             // 0x20
    Vec4_1405B0E00 v30 = g_0000000141576D10;     // 0x30
    short n40 = -1;                         // 0x40
    int n44 = 2; float n48 = 0.0f; float n4C = 0.0f;
    float f50 = 1.0f;                       // 0x50
    float f54 = 0.9f;                       // 0x54
    float f58 = 0.1f;                       // 0x58
    int n5C = 1;                            // 0x5C
    Vec4_1405B0E00 v60 = { 0.25f, 1.0f, 1.0f, 0.0f };    // 0x60
    Vec4_1405B0E00 v70 = { 0.0f, 1.0f, 0.0f, 0.0f };     // 0x70
    Vec4_1405B0E00 v80 = { 0.0f, 0.0f, 0.1f, 0.0f };     // 0x80
    Vec4_1405B0E00 v90 = { 0.0f, 0.7f, 0.0f, 1.0f };     // 0x90
    float fA0 = 1.0f / 60.0f;               // 0xA0
    bool bA4 = true;                        // 0xA4
    bool bA5 = false;                       // 0xA5
    int nA8 = 0;                            // 0xA8
};
struct Component_1405B0E00
{
    bool bFlag = false;                     // 0x00
    Body_1405B0E00 tBody;                    // 0x10
    Ref_1405B0E00 tOwner;                   // 0xB0
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405B0E00>
{
public:
    typedef Component_1405B0E00 value_type;
    allocator() {}
    Component_1405B0E00* allocate(size_t n) { return static_cast<Component_1405B0E00*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405B0E00), alignof(Component_1405B0E00))); }
    void deallocate(Component_1405B0E00* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __declspec(noalias) Component_1405B0E00* std::vector<Component_1405B0E00>::_Emplace_reallocate<Component_1405B0E00>(Component_1405B0E00* const pWhere, Component_1405B0E00&& tValue);   // 0x00000001405CC4D0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template decltype(auto)
// 0x00000001405B0E00
entt::sigh_storage_mixin<entt::storage_adapter_mixin<entt::basic_storage<entt::entity, Component_1405B0E00>>>::emplace<>(entt::registry& tOwner, const entt::entity nEntity);
