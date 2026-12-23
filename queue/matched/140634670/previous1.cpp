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

struct Vec4_140634670 { float x, y, z, w; };
struct Component_140634670
{
    bool bField00 = false;           // 0x00
    float fField04 = 0.0f;           // 0x04
    float fField08 = -32.17405f;     // 0x08
    float fField0C = 0.0f;           // 0x0C
    Vec4_140634670 t10 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x10
    Vec4_140634670 t20 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x20
    Vec4_140634670 t30 = { 1.0f, 0.9f, 0.1f, 0.2f };   // 0x30
    Vec4_140634670 t40 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x40
    float fField50 = 0.0f;           // 0x50
    float fField54 = 0.0f;           // 0x54
    float fField58 = 0.7f;           // 0x58
    bool bField5C = true;            // 0x5C
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140634670>
{
public:
    typedef Component_140634670 value_type;
    allocator() {}
    Component_140634670* allocate(size_t n) { return static_cast<Component_140634670*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140634670), alignof(Component_140634670))); }
    void deallocate(Component_140634670* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140634670* std::vector<Component_140634670>::_Umove(Component_140634670* pFirst, Component_140634670* pLast, Component_140634670* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140634670>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x000000014063D800
template Component_140634670* std::vector<Component_140634670>::_Emplace_reallocate<Component_140634670>(Component_140634670* const pWhere, Component_140634670&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140634670>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140634670>();   // 0x000000014063A300
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140634670&>(const operation, const any&, const void*);   // 0x000000014063FCA0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140634670>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140634670>::resolve() noexcept;   // 0x0000000140629B70
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x0000000140634670
Component_140634670& sub_0000000140634670(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_140634670& tComponent = tRegistry.emplace<Component_140634670>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
