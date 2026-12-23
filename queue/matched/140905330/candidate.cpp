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

// How the feet of a character are set up for its walk; entries are 0x138 bytes and are read by 0x140904DC0.
struct Entry_140905330
{
    char aData[0x138];
};
struct Vector_140907EC0;
struct Entry_1405B70D0;
// A list with room for two entries inside; the capacity's top bit says that the local buffer is in use.
struct Entries_140905330
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0x270];           // 0x18

    Entries_140905330() : pData(aBuffer), nSize(0), nCapacity(2 | 0x8000000000000000) {}
    Entries_140905330(const Entries_140905330& tOther);
    Entries_140905330(Entries_140905330&& tOther);
    Entries_140905330& operator=(Entries_140905330&& tOther);
    ~Entries_140905330();
};
struct Component_140905330
{
    explicit Component_140905330() = default;

    Entries_140905330 tEntries;                     // 0x000
    bool bEnabled = true;                   // 0x288
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140905330>
{
public:
    typedef Component_140905330 value_type;
    allocator() {}
    Component_140905330* allocate(size_t n) { return static_cast<Component_140905330*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140905330), alignof(Component_140905330))); }
    void deallocate(Component_140905330* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_140905330* std::vector<Component_140905330>::_Emplace_reallocate<>(Component_140905330* const pWhere);   // 0x000000014090A5A0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140905330>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140905330>();   // 0x00000001405A6330
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140905330&>(const operation, const any&, const void*);   // 0x000000014090B990
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140905330>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140905330>::resolve() noexcept;   // 0x0000000140888FC0
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140905330;
struct JsonIterator_140905330;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140905330 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140905330 MemberEnd() const;
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    const JsonValue_1406E5560* begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* end() const { return begin() + nSize; }
};
struct JsonMember_140905330
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140905330
{
    const JsonMember_140905330* pMember;

    JsonIterator_140905330(const JsonMember_140905330* p) : pMember(p) {}
    const JsonMember_140905330* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140905330 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140905330 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140905330(reinterpret_cast<const JsonMember_140905330*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140905330 FindMember(const char* pName) const { return JsonIterator_140905330(value.FindMember(pName).pMember); }
    JsonIterator_140905330 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
static __forceinline JsonIterator_140905330 Find(const JsonObject_1406E5560& t, const char* p) { return JsonIterator_140905330(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_140905330 End(const JsonObject_1406E5560& t) { return JsonIterator_140905330(reinterpret_cast<const JsonMember_140905330*>(t.value.nMembers & 0xFFFFFFFFFFFF) + t.value.nSize); }
struct Item_140907EC0;
// The list's add function gives back an empty entry at the end.
struct Vector_140907EC0
{
    Item_140907EC0* Add();   // 0x0000000140907EC0
};
void sub_0000000140904DC0(Item_140907EC0* pEntry, const JsonObject_1406E5560& tObject);   // 0x0000000140904DC0

// 0x0000000140905330
void sub_0000000140905330(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_140905330& tComponent = tRegistry.emplace<Component_140905330>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    const JsonIterator_140905330 itPreset = Find(tObject, "preset");
    if (itPreset != tObject.MemberEnd())
    {
        const JsonObject_1406E5560 tPreset(itPreset->value);
        const JsonIterator_140905330 it = Find(tPreset, "footIKSetup");
        if (it != tPreset.MemberEnd())
        {
            for (const JsonValue_1406E5560& tFoot : it->value)
            {
                Item_140907EC0* const pEntry = reinterpret_cast<Vector_140907EC0*>(&tComponent.tEntries)->Add();
                sub_0000000140904DC0(pEntry, JsonObject_1406E5560(tFoot));
            }
        }
    }
}
