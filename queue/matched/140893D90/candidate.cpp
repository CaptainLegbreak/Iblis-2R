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

// How the feet of a character are set up for its walk; entries are 0x138 bytes and are read by 0x140893820.
struct Entry_140893D90
{
    char aData[0x138];
};
struct Vector_1408968A0;
struct Entry_140548600;
// A list with room for two entries inside; the capacity's top bit says that the local buffer is in use.
struct Entries_140893D90
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aBuffer[0x270];           // 0x18

    Entries_140893D90() : pData(aBuffer), nSize(0), nCapacity(2 | 0x8000000000000000) {}
    Entries_140893D90(const Entries_140893D90& tOther);
    Entries_140893D90(Entries_140893D90&& tOther);
    Entries_140893D90& operator=(Entries_140893D90&& tOther);
    ~Entries_140893D90();
};
struct Component_140893D90
{
    explicit Component_140893D90() = default;

    Entries_140893D90 tEntries;                     // 0x000
    bool bEnabled = true;                   // 0x288
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140893D90>
{
public:
    typedef Component_140893D90 value_type;
    allocator() {}
    Component_140893D90* allocate(size_t n) { return static_cast<Component_140893D90*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140893D90), alignof(Component_140893D90))); }
    void deallocate(Component_140893D90* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_140893D90* std::vector<Component_140893D90>::_Emplace_reallocate<>(Component_140893D90* const pWhere);   // 0x0000000140898F80
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140893D90>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140893D90>();   // 0x0000000140537A00
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140893D90&>(const operation, const any&, const void*);   // 0x000000014089A370
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140893D90>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140893D90>::resolve() noexcept;   // 0x0000000140817C20
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140893D90;
struct JsonIterator_140893D90;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140893D90 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140893D90 MemberEnd() const;
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    const JsonValue_140675930* begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* end() const { return begin() + nSize; }
};
struct JsonMember_140893D90
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140893D90
{
    const JsonMember_140893D90* pMember;

    JsonIterator_140893D90(const JsonMember_140893D90* p) : pMember(p) {}
    const JsonMember_140893D90* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140893D90 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140893D90 JsonValue_140675930::MemberEnd() const { return JsonIterator_140893D90(reinterpret_cast<const JsonMember_140893D90*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140893D90 FindMember(const char* pName) const { return JsonIterator_140893D90(value.FindMember(pName).pMember); }
    JsonIterator_140893D90 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
static __forceinline JsonIterator_140893D90 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_140893D90(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_140893D90 End(const JsonObject_140675930& t) { return JsonIterator_140893D90(reinterpret_cast<const JsonMember_140893D90*>(t.value.nMembers & 0xFFFFFFFFFFFF) + t.value.nSize); }
struct Item_1408968A0;
// The list's add function gives back an empty entry at the end.
struct Vector_1408968A0
{
    Item_1408968A0* Add();   // 0x00000001408968A0
};
void sub_0000000140893820(Item_1408968A0* pEntry, const JsonObject_140675930& tObject);   // 0x0000000140893820

// 0x0000000140893D90
void sub_0000000140893D90(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    const JsonObject_140675930 tReader(tObject);
    Component_140893D90& tComponent = tRegistry.emplace<Component_140893D90>(nEntity);
    sub_0000000140675930(tComponent, tType, tReader);
    const JsonIterator_140893D90 itPreset = Find(tObject, "preset");
    if (itPreset != tObject.MemberEnd())
    {
        const JsonObject_140675930 tPreset(itPreset->value);
        const JsonIterator_140893D90 it = Find(tPreset, "footIKSetup");
        if (it != tPreset.MemberEnd())
        {
            for (const JsonValue_140675930& tFoot : it->value)
            {
                Item_1408968A0* const pEntry = reinterpret_cast<Vector_1408968A0*>(&tComponent.tEntries)->Add();
                sub_0000000140893820(pEntry, JsonObject_140675930(tFoot));
            }
        }
    }
}
