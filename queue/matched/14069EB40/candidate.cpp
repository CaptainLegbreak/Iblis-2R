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

// Eight bytes with a copy of their own; what they hold isn't known.
struct Value_14069EB40
{
    unsigned long long nValue;       // 0x00

    Value_14069EB40() = default;
    Value_14069EB40(const Value_14069EB40& tOther) : nValue(tOther.nValue) {}
};
struct Entry_14069EB40
{
    float fField00;                  // 0x00
    Value_14069EB40 tField08;        // 0x08
    Value_14069EB40 tField10;        // 0x10

    Entry_14069EB40() : fField00(0.0f), tField08{}, tField10{} {}
    Entry_14069EB40(const Entry_14069EB40& tOther) : fField00(tOther.fField00), tField08(tOther.tField08), tField10(tOther.tField10) {}
};
struct Component_14069EB40
{
    Entry_14069EB40 tFirst;          // 0x00
    Entry_14069EB40 tSecond;         // 0x18
    Entry_14069EB40 tThird;          // 0x30
    Entry_14069EB40 tFourth;         // 0x48
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14069EB40>
{
public:
    typedef Component_14069EB40 value_type;
    allocator() {}
    Component_14069EB40* allocate(size_t n) { return static_cast<Component_14069EB40*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14069EB40), alignof(Component_14069EB40))); }
    void deallocate(Component_14069EB40* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_14069EB40* std::vector<Component_14069EB40>::_Umove(Component_14069EB40* pFirst, Component_14069EB40* pLast, Component_14069EB40* pTo);   // 0x000000014068F360
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14069EB40>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x000000014068EB40
template Component_14069EB40* std::vector<Component_14069EB40>::_Emplace_reallocate<Component_14069EB40>(Component_14069EB40* const pWhere, Component_14069EB40&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14069EB40>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14069EB40>();   // 0x00000001404CDA60
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14069EB40&>(const operation, const any&, const void*);   // 0x00000001406A1690
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14069EB40>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14069EB40>::resolve() noexcept;   // 0x0000000140676800
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x000000014069EB40
Component_14069EB40& sub_000000014069EB40(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_14069EB40& tComponent = tRegistry.emplace<Component_14069EB40>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
