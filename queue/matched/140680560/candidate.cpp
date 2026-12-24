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

struct Component_140680560
{
    int nValue;                      // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140680560>
{
public:
    typedef Component_140680560 value_type;
    allocator() {}
    Component_140680560* allocate(size_t n) { return static_cast<Component_140680560*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140680560), alignof(Component_140680560))); }
    void deallocate(Component_140680560* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};

template<> template<> entt::storage_traits<entt::entity, Component_140680560>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140680560>();   // 0x0000000140687D60
// iblis: differs EnTT's own name for it
template<> template<> Component_140680560& entt::basic_storage<entt::entity, Component_140680560>::emplace<>(const entt::entity nEntity);   // 0x0000000140687F70
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140680560&>(const operation, const any&, const void*);   // 0x00000001406903C0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140680560>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140680560>::resolve() noexcept;   // 0x00000001406774C0
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140680560
Component_140680560& sub_0000000140680560(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140680560& tComponent = tRegistry.emplace<Component_140680560>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
