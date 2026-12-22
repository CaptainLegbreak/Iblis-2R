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

// Eight bytes with a copy of their own; what they hold isn't known.
struct Value_14070E840
{
    unsigned long long nValue;       // 0x00

    Value_14070E840() = default;
    Value_14070E840(const Value_14070E840& tOther) : nValue(tOther.nValue) {}
};
struct Entry_14070E840
{
    float fField00;                  // 0x00
    Value_14070E840 tField08;        // 0x08
    Value_14070E840 tField10;        // 0x10

    Entry_14070E840() : fField00(0.0f), tField08{}, tField10{} {}
    Entry_14070E840(const Entry_14070E840& tOther) : fField00(tOther.fField00), tField08(tOther.tField08), tField10(tOther.tField10) {}
};
struct Component_14070E840
{
    Entry_14070E840 tFirst;          // 0x00
    Entry_14070E840 tSecond;         // 0x18
    Entry_14070E840 tThird;          // 0x30
    Entry_14070E840 tFourth;         // 0x48
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14070E840>
{
public:
    typedef Component_14070E840 value_type;
    allocator() {}
    Component_14070E840* allocate(size_t n) { return static_cast<Component_14070E840*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14070E840), alignof(Component_14070E840))); }
    void deallocate(Component_14070E840* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> Component_14070E840* std::vector<Component_14070E840>::_Umove(Component_14070E840* pFirst, Component_14070E840* pLast, Component_14070E840* pTo);   // 0x00000001406FEF90
// iblis: differs the standard library's own name for it
template<> [[noreturn]] void std::vector<Component_14070E840>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x00000001406FE770
template Component_14070E840* std::vector<Component_14070E840>::_Emplace_reallocate<Component_14070E840>(Component_14070E840* const pWhere, Component_14070E840&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14070E840>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14070E840>();   // 0x000000014053C300
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14070E840&>(const operation, const any&, const void*);   // 0x0000000140711390
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14070E840>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14070E840>::resolve() noexcept;   // 0x00000001406E6430
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x000000014070E840
Component_14070E840& sub_000000014070E840(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_14070E840& tComponent = tRegistry.emplace<Component_14070E840>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
