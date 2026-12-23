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

struct Item_1406039F0;
// A small vector: room for 8 items inside it, on the heap when it grows past them.
struct SmallVector_1406039F0
{
    Item_1406039F0* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x20];            // 0x18

    SmallVector_1406039F0() { pData = reinterpret_cast<Item_1406039F0*>(aStorage); nCount = 0; nCapacity = 8; bInside = 1; }
    void Set(Item_1406039F0* p, unsigned long long n) { pData = p; nCapacity = n; bInside = 1; }
    SmallVector_1406039F0(const SmallVector_1406039F0&);
};
// A red-black tree's end node and size, as EASTL lays them out.
struct Tree_1406039F0
{
    void* pRight;
    void* pLeft;
    void* pParent;
    unsigned char nColor;
    unsigned long long nSize;

    Tree_1406039F0() { Reset(); }
    Tree_1406039F0(const Tree_1406039F0&);
    void Reset() { pLeft = this; pParent = this; nColor = 0; nSize = 0; }
};
// The settings: only the first name hash has its value from the declaration, the constructor sets the rest.
struct Settings_1406039F0
{
    unsigned int nField00 = 0x811C9DC5;
    float fField04;
    float fField08;
    Tree_1406039F0 tTree;
    SmallVector_1406039F0 tItems;
    bool bField70;
    int nField74;
    unsigned int nField78;
    float fField7C;
    float fField80;
    Settings_1406039F0() { fField04 = 0.25f; fField08 = 0.25f; bField70 = true; nField74 = -1; nField78 = 0x811C9DC5; fField7C = 0.25f; fField80 = 0.25f; }
    Settings_1406039F0(const Settings_1406039F0&);
};
struct Component_1406039F0
{
    Settings_1406039F0 tSettings;
    Component_1406039F0() = default;
    Component_1406039F0(const Component_1406039F0& tOther);
    Component_1406039F0(Component_1406039F0&& tOther);
    Component_1406039F0& operator=(const Component_1406039F0& tOther);
    Component_1406039F0& operator=(Component_1406039F0&& tOther);
    ~Component_1406039F0();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1406039F0>
{
public:
    typedef Component_1406039F0 value_type;
    allocator() {}
    Component_1406039F0* allocate(size_t n) { return static_cast<Component_1406039F0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1406039F0), alignof(Component_1406039F0))); }
    void deallocate(Component_1406039F0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_1406039F0* std::vector<Component_1406039F0>::_Emplace_reallocate<>(Component_1406039F0* const pWhere);   // 0x0000000140604BC0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1406039F0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1406039F0>();   // 0x000000014058FEA0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1406039F0&>(const operation, const any&, const void*);   // 0x0000000140605270
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1406039F0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1406039F0>::resolve() noexcept;   // 0x0000000140578E50
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x00000001406039F0
Component_1406039F0& sub_00000001406039F0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_1406039F0& tComponent = tRegistry.emplace<Component_1406039F0>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
