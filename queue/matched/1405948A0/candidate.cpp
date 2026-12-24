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

struct Item_1405948A0;
// A small vector: room for 4 items inside it, on the heap when it grows past them.
struct SmallVector_1405948A0
{
    Item_1405948A0* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x300];            // 0x18

    SmallVector_1405948A0() { pData = nullptr; nCount = 0; nCapacity = 0; bInside = 0; pData = reinterpret_cast<Item_1405948A0*>(aStorage); nCapacity = 4; bInside = 1; }
    SmallVector_1405948A0(const SmallVector_1405948A0&);
};
// A pointer to an object and one to its reference counts.
struct Reference_1405948A0
{
    void* pObject;
    void* pCounts;

    Reference_1405948A0() { pObject = nullptr; pCounts = nullptr; }
    Reference_1405948A0(const Reference_1405948A0&);
};
struct Component_1405948A0
{
    SmallVector_1405948A0 tItems;     // 0x00
    Reference_1405948A0 tReference;   // 0x318

    Component_1405948A0() = default;
    Component_1405948A0(const Component_1405948A0& tOther);
    Component_1405948A0(Component_1405948A0&& tOther);
    Component_1405948A0& operator=(const Component_1405948A0& tOther);
    Component_1405948A0& operator=(Component_1405948A0&& tOther);
    ~Component_1405948A0();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405948A0>
{
public:
    typedef Component_1405948A0 value_type;
    allocator() {}
    Component_1405948A0* allocate(size_t n) { return static_cast<Component_1405948A0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_1405948A0), alignof(Component_1405948A0))); }
    void deallocate(Component_1405948A0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1405948A0* std::vector<Component_1405948A0>::_Emplace_reallocate<>(Component_1405948A0* const pWhere);   // 0x0000000140595B70
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1405948A0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1405948A0>();   // 0x00000001405212C0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1405948A0&>(const operation, const any&, const void*);   // 0x00000001405962C0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1405948A0>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1405948A0>::resolve() noexcept;   // 0x000000014050A550
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x00000001405948A0
Component_1405948A0& sub_00000001405948A0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_1405948A0& tComponent = tRegistry.emplace<Component_1405948A0>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
