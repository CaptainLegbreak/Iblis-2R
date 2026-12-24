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

struct Component_140685000
{
    int nField00 = 0;                // 0x00
    int nField04 = -1;               // 0x04
    int nField08 = -1;               // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140685000>
{
public:
    typedef Component_140685000 value_type;
    allocator() {}
    Component_140685000* allocate(size_t n) { return static_cast<Component_140685000*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140685000), alignof(Component_140685000))); }
    void deallocate(Component_140685000* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140685000* std::vector<Component_140685000>::_Umove(Component_140685000* pFirst, Component_140685000* pLast, Component_140685000* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140685000>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x000000014068C230
template Component_140685000* std::vector<Component_140685000>::_Emplace_reallocate<Component_140685000>(Component_140685000* const pWhere, Component_140685000&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140685000>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140685000>();   // 0x00000001404CCF20
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140685000&>(const operation, const any&, const void*);   // 0x0000000140691380
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140685000>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140685000>::resolve() noexcept;   // 0x0000000140676910
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140685000
Component_140685000& sub_0000000140685000(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140685000& tComponent = tRegistry.emplace<Component_140685000>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
