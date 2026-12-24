// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object.
// iblis: std:c++17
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

struct Vec3_140896AB0
{
    float x = 0.3f, y = 0.3f, z = 0.3f;
};
struct Range_140896AB0
{
    Vec3_140896AB0 vSize;                           // 0x00
    float f0C = 1.0f;                       // 0x0C
    float f10 = 1.5f;                       // 0x10
    float f14 = 2.0f;                       // 0x14
};
struct Pair_140896AB0
{
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
};
struct Vec3z_140896AB0 { float x = 0.0f, y = 0.0f, z = 0.0f; };
struct Component_140896AB0
{
    struct Clear_140896AB0 { void * f00, *f08, *f10, *f18, *f20, *f28, *f30, *f38, *f40; } tClear = {};         // 0x00
    int n48 = 0;                            // 0x48
    float f4C = 1.0f;                       // 0x4C
    bool b50 = false;                       // 0x50
    bool b51 = false;                       // 0x51
    bool b52 = false;                       // 0x52
    Range_140896AB0 tFirst;                         // 0x54
    Range_140896AB0 tSecond;                        // 0x6C
    float f84 = 0.3f;                       // 0x84
    float f88 = 0.325f;                     // 0x88
    float f8C = 1.0f;                       // 0x8C
    bool b90 = false;                       // 0x90
    bool b91 = false;                       // 0x91
    bool b92 = false;                       // 0x92
    entt::entity nFirst = entt::null;       // 0x94
    entt::entity nSecond = entt::null;      // 0x98
    entt::entity nThird = entt::null;       // 0x9C
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140896AB0>
{
public:
    typedef Component_140896AB0 value_type;
    allocator() {}
    Component_140896AB0* allocate(size_t n) { return static_cast<Component_140896AB0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140896AB0), alignof(Component_140896AB0))); }
    void deallocate(Component_140896AB0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_140896AB0>::push_back(Component_140896AB0&& tValue);   // 0x0000000140854FF0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140896AB0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140896AB0>();   // 0x0000000140524380
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140896AB0&>(const operation, const any&, const void*);   // 0x000000014089A450
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140896AB0>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140896AB0>::resolve() noexcept;   // 0x00000001408188D0
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140896AB0;
struct JsonIterator_140896AB0;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140896AB0 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140896AB0 MemberEnd() const;
};
struct JsonMember_140896AB0
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140896AB0
{
    const JsonMember_140896AB0* pMember;

    JsonIterator_140896AB0(const JsonMember_140896AB0* p) : pMember(p) {}
    const JsonMember_140896AB0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140896AB0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140896AB0 JsonValue_140675930::MemberEnd() const { return JsonIterator_140896AB0(reinterpret_cast<const JsonMember_140896AB0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140896AB0 FindMember(const char* pName) const { return JsonIterator_140896AB0(value.FindMember(pName).pMember); }
    JsonIterator_140896AB0 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140896AB0
Component_140896AB0& sub_0000000140896AB0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140896AB0& tComponent = tRegistry.emplace<Component_140896AB0>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
