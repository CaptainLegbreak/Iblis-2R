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

struct Component_14081F520
{
    unsigned char nValue = 0xFF;     // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14081F520>
{
public:
    typedef Component_14081F520 value_type;
    allocator() {}
    Component_14081F520* allocate(size_t n) { return static_cast<Component_14081F520*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14081F520), alignof(Component_14081F520))); }
    void deallocate(Component_14081F520* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};

template<> template<> entt::storage_traits<entt::entity, Component_14081F520>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14081F520>();   // 0x00000001405373A0
// iblis: differs EnTT's own name for it
template<> template<> Component_14081F520& entt::basic_storage<entt::entity, Component_14081F520>::emplace<>(const entt::entity nEntity);   // 0x0000000140847E20
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14081F520&>(const operation, const any&, const void*);   // 0x0000000140858840
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14081F520>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14081F520>::resolve() noexcept;   // 0x0000000140818E20
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x000000014081F520
Component_14081F520& sub_000000014081F520(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_14081F520& tComponent = tRegistry.emplace<Component_14081F520>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
