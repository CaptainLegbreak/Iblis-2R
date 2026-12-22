// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object, then puts its
// two boxes in order and keeps their extents from being too small.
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

struct Vec3_14070BAA0
{
    float v[3];

    Vec3_14070BAA0() = default;
    Vec3_14070BAA0(float fX, float fY, float fZ) { v[0] = fX; v[1] = fY; v[2] = fZ; }
};
struct Component_14070BAA0
{
    Vec3_14070BAA0 tField00;         // 0x00
    Vec3_14070BAA0 tFirstMin;        // 0x0C
    Vec3_14070BAA0 tFirstMax;        // 0x18
    Vec3_14070BAA0 tFirstExtent;     // 0x24
    Vec3_14070BAA0 tSecondMin;       // 0x30
    Vec3_14070BAA0 tSecondMax;       // 0x3C
    Vec3_14070BAA0 tSecondExtent;    // 0x48
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14070BAA0>
{
public:
    typedef Component_14070BAA0 value_type;
    allocator() {}
    Component_14070BAA0* allocate(size_t n) { return static_cast<Component_14070BAA0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14070BAA0), alignof(Component_14070BAA0))); }
    void deallocate(Component_14070BAA0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_14070BAA0* std::vector<Component_14070BAA0>::_Umove(Component_14070BAA0* pFirst, Component_14070BAA0* pLast, Component_14070BAA0* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_14070BAA0>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// 0x00000001407107B0
template Component_14070BAA0* std::vector<Component_14070BAA0>::_Emplace_reallocate<Component_14070BAA0>(Component_14070BAA0* const pWhere, Component_14070BAA0&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14070BAA0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14070BAA0>();   // 0x00000001406F8C80
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14070BAA0&>(const operation, const any&, const void*);   // 0x0000000140710F30
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14070BAA0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14070BAA0>::resolve() noexcept;   // 0x00000001406E7750
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

template <class T> static __forceinline const T& Lesser(const T& a, const T& b) { return b > a ? a : b; }
template <class T> static __forceinline const T& Greater(const T& a, const T& b) { return a > b ? a : b; }
static __forceinline Vec3_14070BAA0 Min(const Vec3_14070BAA0& a, const Vec3_14070BAA0& b)
{
    Vec3_14070BAA0 t;
    for (int i = 0; i < 3; ++i)
        t.v[i] = Lesser(a.v[i], b.v[i]);
    return Vec3_14070BAA0(t.v[0], t.v[1], t.v[2]);
}
static __forceinline Vec3_14070BAA0 Max(const Vec3_14070BAA0& a, const Vec3_14070BAA0& b)
{
    Vec3_14070BAA0 t;
    for (int i = 0; i < 3; ++i)
        t.v[i] = Greater(a.v[i], b.v[i]);
    return Vec3_14070BAA0(t.v[0], t.v[1], t.v[2]);
}
static __forceinline Vec3_14070BAA0 Abs(const Vec3_14070BAA0& a) { Vec3_14070BAA0 t; for (int i = 0; i < 3; ++i) t.v[i] = fabsf(a.v[i]); return t; }

// 0x000000014070BAA0
void sub_000000014070BAA0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_14070BAA0& tComponent = tRegistry.emplace<Component_14070BAA0>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    Vec3_14070BAA0 a;
    Vec3_14070BAA0 b;
    a = tComponent.tFirstMin;
    b = tComponent.tFirstMax;
    tComponent.tFirstMin = Min(a, b);
    tComponent.tFirstMax = Max(a, b);
    a = tComponent.tSecondMin;
    b = tComponent.tSecondMax;
    tComponent.tSecondMin = Min(a, b);
    tComponent.tSecondMax = Max(a, b);
    tComponent.tFirstExtent = Max(Abs(tComponent.tFirstExtent), Vec3_14070BAA0(0.01f, 0.01f, 0.01f));
    tComponent.tSecondExtent = Max(Abs(tComponent.tSecondExtent), Vec3_14070BAA0(0.01f, 0.01f, 0.01f));
}
