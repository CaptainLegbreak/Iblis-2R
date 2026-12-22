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

struct Component_140587380
{
    long long aValues[27];           // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140587380>
{
public:
    typedef Component_140587380 value_type;
    allocator() {}
    Component_140587380* allocate(size_t n) { return static_cast<Component_140587380*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140587380), alignof(Component_140587380))); }
    void deallocate(Component_140587380* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};

template<> template<> entt::storage_traits<entt::entity, Component_140587380>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140587380>();   // 0x000000014058F5A0
// iblis: differs EnTT's own name for it
template<> template<> Component_140587380& entt::basic_storage<entt::entity, Component_140587380>::emplace<>(const entt::entity nEntity);   // 0x00000001405A4970
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140587380&>(const operation, const any&, const void*);   // 0x00000001405D26B0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140587380>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140587380>::resolve() noexcept;   // 0x00000001405794B0
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x0000000140587380
Component_140587380& sub_0000000140587380(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_140587380& tComponent = tRegistry.emplace<Component_140587380>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
