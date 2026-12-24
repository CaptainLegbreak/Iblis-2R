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

struct Item_140594B20;
// A small vector: room for 8 items inside it, on the heap when it grows past them.
struct SmallVector_140594B20
{
    Item_140594B20* pData;            // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bInside : 1;  // the storage inside the object is used
    char aStorage[0x20];            // 0x18

    SmallVector_140594B20() { pData = reinterpret_cast<Item_140594B20*>(aStorage); nCount = 0; nCapacity = 8; bInside = 1; }
    void Set(Item_140594B20* p, unsigned long long n) { pData = p; nCapacity = n; bInside = 1; }
    SmallVector_140594B20(const SmallVector_140594B20&);
};
// A red-black tree's end node and size, as EASTL lays them out.
struct Tree_140594B20
{
    void* pRight;
    void* pLeft;
    void* pParent;
    unsigned char nColor;
    unsigned long long nSize;

    Tree_140594B20() { Reset(); }
    Tree_140594B20(const Tree_140594B20&);
    void Reset() { pLeft = this; pParent = this; nColor = 0; nSize = 0; }
};
// The settings: only the first name hash has its value from the declaration, the constructor sets the rest.
struct Settings_140594B20
{
    unsigned int nField00 = 0x811C9DC5;
    float fField04;
    float fField08;
    Tree_140594B20 tTree;
    SmallVector_140594B20 tItems;
    bool bField70;
    int nField74;
    unsigned int nField78;
    float fField7C;
    float fField80;
    Settings_140594B20() { fField04 = 0.25f; fField08 = 0.25f; bField70 = true; nField74 = -1; nField78 = 0x811C9DC5; fField7C = 0.25f; fField80 = 0.25f; }
    Settings_140594B20(const Settings_140594B20&);
};
struct Component_140594B20
{
    Settings_140594B20 tSettings;
    Component_140594B20() = default;
    Component_140594B20(const Component_140594B20& tOther);
    Component_140594B20(Component_140594B20&& tOther);
    Component_140594B20& operator=(const Component_140594B20& tOther);
    Component_140594B20& operator=(Component_140594B20&& tOther);
    ~Component_140594B20();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140594B20>
{
public:
    typedef Component_140594B20 value_type;
    allocator() {}
    Component_140594B20* allocate(size_t n) { return static_cast<Component_140594B20*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140594B20), alignof(Component_140594B20))); }
    void deallocate(Component_140594B20* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_140594B20* std::vector<Component_140594B20>::_Emplace_reallocate<>(Component_140594B20* const pWhere);   // 0x0000000140595CF0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140594B20>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140594B20>();   // 0x00000001405214D0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140594B20&>(const operation, const any&, const void*);   // 0x00000001405963A0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140594B20>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140594B20>::resolve() noexcept;   // 0x000000014050A440
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140594B20
Component_140594B20& sub_0000000140594B20(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140594B20& tComponent = tRegistry.emplace<Component_140594B20>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
