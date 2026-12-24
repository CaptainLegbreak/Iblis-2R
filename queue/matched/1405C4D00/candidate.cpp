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

struct Vec4_1405C4D00 { float x, y, z, w; };
struct Component_1405C4D00
{
    bool bField00 = false;           // 0x00
    float fField04 = 0.0f;           // 0x04
    float fField08 = -32.17405f;     // 0x08
    float fField0C = 0.0f;           // 0x0C
    Vec4_1405C4D00 t10 = { 0.0f, 0.0f, 0.0f, 1.0f };   // 0x10
    Vec4_1405C4D00 t20 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x20
    Vec4_1405C4D00 t30 = { 1.0f, 0.9f, 0.1f, 0.2f };   // 0x30
    Vec4_1405C4D00 t40 = { 1.0f, 1.0f, 0.0f, 0.0f };   // 0x40
    float fField50 = 0.0f;           // 0x50
    float fField54 = 0.0f;           // 0x54
    float fField58 = 0.7f;           // 0x58
    bool bField5C = true;            // 0x5C
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405C4D00>
{
public:
    typedef Component_1405C4D00 value_type;
    allocator() {}
    Component_1405C4D00* allocate(size_t n) { return static_cast<Component_1405C4D00*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405C4D00), alignof(Component_1405C4D00))); }
    void deallocate(Component_1405C4D00* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1405C4D00* std::vector<Component_1405C4D00>::_Umove(Component_1405C4D00* pFirst, Component_1405C4D00* pLast, Component_1405C4D00* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1405C4D00>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x00000001405CDE90
template Component_1405C4D00* std::vector<Component_1405C4D00>::_Emplace_reallocate<Component_1405C4D00>(Component_1405C4D00* const pWhere, Component_1405C4D00&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1405C4D00>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1405C4D00>();   // 0x00000001405CA990
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1405C4D00&>(const operation, const any&, const void*);   // 0x00000001405D0330
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1405C4D00>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1405C4D00>::resolve() noexcept;   // 0x00000001405BA200
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x00000001405C4D00
Component_1405C4D00& sub_00000001405C4D00(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_1405C4D00& tComponent = tRegistry.emplace<Component_1405C4D00>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
