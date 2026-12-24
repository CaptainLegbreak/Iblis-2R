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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct Element_14050F030
{
    char _unk0x00[0x10];
};
struct Member38_14050F630
{
    Element_14050F030* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
};
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310
struct Array_14069E910
{
    Member38_14050F630 tArray;              // 0x00
    Element_14050F030 aStorage[16];         // 0x18

    Array_14069E910() { tArray.nCount = 0; tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; }
    Array_14069E910(Array_14069E910&& tOther)
    {
        tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; tArray.nCount = 0;
        sub_0000000140510310(&tArray, &tOther.tArray);
    }
    Array_14069E910& operator=(Array_14069E910&&);
    ~Array_14069E910()
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)tArray.pData, (SharedPtr_1404D9940*)(tArray.pData + tArray.nCount));
        if (tArray.nCapacity >= 0)
        {
            void* pMemory = tArray.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tArray.pData = nullptr;
        }
    }
};
struct Component_14069E910
{
    Array_14069E910 tValues;                // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14069E910>
{
public:
    typedef Component_14069E910 value_type;
    allocator() {}
    Component_14069E910* allocate(size_t n) { return static_cast<Component_14069E910*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14069E910), alignof(Component_14069E910))); }
    void deallocate(Component_14069E910* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14069E910* std::vector<Component_14069E910>::_Emplace_reallocate<Component_14069E910>(Component_14069E910* const pWhere, Component_14069E910&& tValue);   // 0x00000001406A07D0
// iblis: differs the standard library's own name for it


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14069E910>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14069E910>();   // 0x000000014069F770
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14069E910&>(const operation, const any&, const void*);   // 0x00000001406A15B0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14069E910>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14069E910>::resolve() noexcept;   // 0x0000000140677190
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x000000014069E910
Component_14069E910& sub_000000014069E910(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_14069E910& tComponent = tRegistry.emplace<Component_14069E910>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
