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

struct Component_1408A1400
{
    int aValues[11];                 // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1408A1400>
{
public:
    typedef Component_1408A1400 value_type;
    allocator() {}
    Component_1408A1400* allocate(size_t n) { return static_cast<Component_1408A1400*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1408A1400), alignof(Component_1408A1400))); }
    void deallocate(Component_1408A1400* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};

template<> template<> entt::storage_traits<entt::entity, Component_1408A1400>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1408A1400>();   // 0x00000001408BB760
// iblis: differs EnTT's own name for it
template<> template<> Component_1408A1400& entt::basic_storage<entt::entity, Component_1408A1400>::emplace<>(const entt::entity nEntity);   // 0x00000001408BB970
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1408A1400&>(const operation, const any&, const void*);   // 0x00000001408CBA40
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1408A1400>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1408A1400>::resolve() noexcept;   // 0x00000001408892F0
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x00000001408A1400
Component_1408A1400& sub_00000001408A1400(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_1408A1400& tComponent = tRegistry.emplace<Component_1408A1400>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
