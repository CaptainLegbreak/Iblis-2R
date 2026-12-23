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

struct Component_1406F4C30
{
    int nField00 = 0;                // 0x00
    int nField04 = -1;               // 0x04
    int nField08 = -1;               // 0x08
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1406F4C30>
{
public:
    typedef Component_1406F4C30 value_type;
    allocator() {}
    Component_1406F4C30* allocate(size_t n) { return static_cast<Component_1406F4C30*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1406F4C30), alignof(Component_1406F4C30))); }
    void deallocate(Component_1406F4C30* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_1406F4C30* std::vector<Component_1406F4C30>::_Umove(Component_1406F4C30* pFirst, Component_1406F4C30* pLast, Component_1406F4C30* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_1406F4C30>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x00000001406FBE60
template Component_1406F4C30* std::vector<Component_1406F4C30>::_Emplace_reallocate<Component_1406F4C30>(Component_1406F4C30* const pWhere, Component_1406F4C30&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1406F4C30>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1406F4C30>();   // 0x000000014053B7C0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1406F4C30&>(const operation, const any&, const void*);   // 0x0000000140700FB0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1406F4C30>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1406F4C30>::resolve() noexcept;   // 0x00000001406E6540
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x00000001406F4C30
Component_1406F4C30& sub_00000001406F4C30(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_1406F4C30& tComponent = tRegistry.emplace<Component_1406F4C30>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
