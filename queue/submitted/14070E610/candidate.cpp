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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
struct Element_14057DA40
{
    char _unk0x00[0x10];
};
struct Member38_14057E040
{
    Element_14057DA40* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage inside the object)
};
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
struct Array_14070E610
{
    Member38_14057E040 tArray;              // 0x00
    Element_14057DA40 aStorage[16];         // 0x18

    Array_14070E610() { tArray.nCount = 0; tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; }
    Array_14070E610(Array_14070E610&& tOther)
    {
        tArray.pData = aStorage; tArray.nCapacity = 0x8000000000000010ull; tArray.nCount = 0;
        sub_000000014057ED20(&tArray, &tOther.tArray);
    }
    Array_14070E610& operator=(Array_14070E610&&);
    ~Array_14070E610()
    {
        sub_0000000140548190((SharedPtr_140548190*)tArray.pData, (SharedPtr_140548190*)(tArray.pData + tArray.nCount));
        if (tArray.nCapacity >= 0)
        {
            void* pMemory = tArray.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tArray.pData = nullptr;
        }
    }
};
struct Component_14070E610
{
    Array_14070E610 tValues;                // 0x00
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14070E610>
{
public:
    typedef Component_14070E610 value_type;
    allocator() {}
    Component_14070E610* allocate(size_t n) { return static_cast<Component_14070E610*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14070E610), alignof(Component_14070E610))); }
    void deallocate(Component_14070E610* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14070E610* std::vector<Component_14070E610>::_Emplace_reallocate<Component_14070E610>(Component_14070E610* const pWhere, Component_14070E610&& tValue);   // 0x00000001407104D0
// iblis: differs the standard library's own name for it


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14070E610>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14070E610>();   // 0x000000014070F470
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14070E610&>(const operation, const any&, const void*);   // 0x00000001407112B0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14070E610>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14070E610>::resolve() noexcept;   // 0x00000001406E6DC0
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// 0x000000014070E610
Component_14070E610& sub_000000014070E610(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_14070E610& tComponent = tRegistry.emplace<Component_14070E610>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
