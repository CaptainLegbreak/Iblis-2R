// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object.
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

struct Vec3_1409080D0
{
    float x = 0.3f, y = 0.3f, z = 0.3f;
};
struct Range_1409080D0
{
    Vec3_1409080D0 vSize;                           // 0x00
    float f0C = 1.0f;                       // 0x0C
    float f10 = 1.5f;                       // 0x10
    float f14 = 2.0f;                       // 0x14
};
struct Pair_1409080D0
{
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
};
struct Vec3z_1409080D0 { float x = 0.0f, y = 0.0f, z = 0.0f; };
struct Component_1409080D0
{
    struct Clear_1409080D0 { void * f00, *f08, *f10, *f18, *f20, *f28, *f30, *f38, *f40; } tClear = {};         // 0x00
    int n48 = 0;                            // 0x48
    float f4C = 1.0f;                       // 0x4C
    bool b50 = false;                       // 0x50
    bool b51 = false;                       // 0x51
    bool b52 = false;                       // 0x52
    Range_1409080D0 tFirst;                         // 0x54
    Range_1409080D0 tSecond;                        // 0x6C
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
class std::allocator<Component_1409080D0>
{
public:
    typedef Component_1409080D0 value_type;
    allocator() {}
    Component_1409080D0* allocate(size_t n) { return static_cast<Component_1409080D0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1409080D0), alignof(Component_1409080D0))); }
    void deallocate(Component_1409080D0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_1409080D0>::push_back(Component_1409080D0&& tValue);   // 0x00000001408C64F0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1409080D0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1409080D0>();   // 0x0000000140592D10
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1409080D0&>(const operation, const any&, const void*);   // 0x000000014090BA70
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1409080D0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1409080D0>::resolve() noexcept;   // 0x0000000140889C70
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1409080D0;
struct JsonIterator_1409080D0;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1409080D0 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1409080D0 MemberEnd() const;
};
struct JsonMember_1409080D0
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_1409080D0
{
    const JsonMember_1409080D0* pMember;

    JsonIterator_1409080D0(const JsonMember_1409080D0* p) : pMember(p) {}
    const JsonMember_1409080D0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1409080D0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1409080D0 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_1409080D0(reinterpret_cast<const JsonMember_1409080D0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_1409080D0 FindMember(const char* pName) const { return JsonIterator_1409080D0(value.FindMember(pName).pMember); }
    JsonIterator_1409080D0 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x00000001409080D0
Component_1409080D0& sub_00000001409080D0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_1409080D0& tComponent = tRegistry.emplace<Component_1409080D0>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
