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

struct Vec3_140899CB0 { float x, y, z; };
struct Vec4_140899CB0 { float x, y, z, w; };
// a value that may be missing
struct OptionalVec4_140899CB0
{
    union
    {
        char cEmpty;
        Vec4_140899CB0 tValue;       // 0x00
    };
    bool bHasValue;                  // 0x10

    OptionalVec4_140899CB0() : bHasValue(false) {}
    OptionalVec4_140899CB0(OptionalVec4_140899CB0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    ~OptionalVec4_140899CB0() { bHasValue = false; }
    OptionalVec4_140899CB0& operator=(OptionalVec4_140899CB0&& o)
    {
        bHasValue = o.bHasValue;
        if (bHasValue)
            tValue = o.tValue;
        return *this;
    }
};
struct alignas(16) Component_140899CB0
{
    float fField00 = 0.0f;           // 0x00
    Vec3_140899CB0 tField04 = {};    // 0x04
    OptionalVec4_140899CB0 tField10; // 0x10
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140899CB0>
{
public:
    typedef Component_140899CB0 value_type;
    allocator() {}
    Component_140899CB0* allocate(size_t n) { return static_cast<Component_140899CB0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140899CB0), alignof(Component_140899CB0))); }
    void deallocate(Component_140899CB0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140899CB0* std::vector<Component_140899CB0>::_Umove(Component_140899CB0* pFirst, Component_140899CB0* pLast, Component_140899CB0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140899CB0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x00000001408C3E20
template Component_140899CB0* std::vector<Component_140899CB0>::_Emplace_reallocate<Component_140899CB0>(Component_140899CB0* const pWhere, Component_140899CB0&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140899CB0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140899CB0>();   // 0x000000014053BC10
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140899CB0&>(const operation, const any&, const void*);   // 0x00000001408CAAA0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140899CB0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140899CB0>::resolve() noexcept;   // 0x0000000140889940
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x0000000140899CB0
Component_140899CB0& sub_0000000140899CB0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_140899CB0& tComponent = tRegistry.emplace<Component_140899CB0>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
