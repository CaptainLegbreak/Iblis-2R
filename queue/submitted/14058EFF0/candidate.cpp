// EnTT 3.6 (MIT): adds an entity's list of effect files, read from its JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <type_traits>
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
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// The first 24 bytes of every string; the capacity's top bit marks that its own buffer is in use.
struct StringBase_14058EFF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct String_140064800 : StringBase_14058EFF0
{
    char aBuffer[0x9B];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    __forceinline ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct String_000000014005D040 : StringBase_14058EFF0
{
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// A text with room for nRoom characters inside it.
template <int nRoom> struct Text_14058EFF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[nRoom];                    // 0x18

    Text_14058EFF0() { nSize = 0; pData = aBuffer; *pData = 0; nCapacity = nRoom - 1; bLocal = 1;  }
};
// What a class has attached: where, how, and the state machine it follows.
struct Item_14058EFF0
{
    int nClass;                             // 0x00
    unsigned char nLocation;                // 0x04
    int nParam;                             // 0x08
    Text_14058EFF0<0x9B> sFile;             // 0x10
    void* pMachine = nullptr;               // 0xC8
};
struct Vector_0000000140594310
{
    void Reserve(unsigned long long nRequired);   // 0x0000000140594310
};
// An array with room for eight of them; the capacity's top bit marks that this room is in use.
struct Items_14058EFF0
{
    Item_14058EFF0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    alignas(8) char aRoom[8 * sizeof(Item_14058EFF0)];   // 0x18

    __forceinline Items_14058EFF0()
    {
        nSize = 0;
        pData = reinterpret_cast<Item_14058EFF0*>(aRoom);
        nCapacity = 8; bLocal = 1;
    }
    Items_14058EFF0(Items_14058EFF0&& other);
    Items_14058EFF0& operator=(Items_14058EFF0&& other);
    void Reserve(unsigned long long nRequired) { reinterpret_cast<Vector_0000000140594310*>(this)->Reserve(nRequired); }
    __forceinline Item_14058EFF0& Add()
    {
        const unsigned long long nRoom = nCapacity;
        if (nSize == nRoom)
            Reserve(nRoom + 1);
        Item_14058EFF0* const pNew = new (static_cast<void*>(pData + nSize)) Item_14058EFF0();
        ++nSize;
        return *pNew;
    }
};
struct Component_14058EFF0
{
    explicit Component_14058EFF0() = default;

    Items_14058EFF0 tItems;                 // 0x000
    void* p698 = nullptr;                   // 0x698
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14058EFF0>
{
public:
    typedef Component_14058EFF0 value_type;
    allocator() {}
    Component_14058EFF0* allocate(size_t n) { return static_cast<Component_14058EFF0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14058EFF0), alignof(Component_14058EFF0))); }
    void deallocate(Component_14058EFF0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_14058EFF0* std::vector<Component_14058EFF0>::_Emplace_reallocate<>(Component_14058EFF0* const pWhere);   // 0x0000000140595090
// iblis: differs the standard library's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14058EFF0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14058EFF0>();   // 0x000000014051E9A0
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_14058EFF0;
struct JsonIterator_14058EFF0;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_14058EFF0 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_14058EFF0 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 10) & 1; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonMember_14058EFF0* Members() const { return reinterpret_cast<const JsonMember_14058EFF0*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* end() const { return begin() + nSize; }
};
struct JsonMember_14058EFF0
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_14058EFF0
{
    const JsonMember_14058EFF0* pMember;

    JsonIterator_14058EFF0(const JsonMember_14058EFF0* p) : pMember(p) {}
    const JsonMember_14058EFF0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_14058EFF0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_14058EFF0 JsonValue_140675930::MemberEnd() const { return JsonIterator_14058EFF0(reinterpret_cast<const JsonMember_14058EFF0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_14058EFF0 FindMember(const char* pName) const { return JsonIterator_14058EFF0(value.FindMember(pName).pMember); }
    JsonIterator_14058EFF0 MemberEnd() const { return value.MemberEnd(); }
};
static __forceinline JsonIterator_14058EFF0 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_14058EFF0(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_14058EFF0 End(const JsonObject_140675930& t) { return JsonIterator_14058EFF0(t.value.Members() + t.value.nSize); }
static __forceinline JsonIterator_14058EFF0 End2(const JsonObject_140675930 t) { return t.MemberEnd(); }

static __forceinline String_000000014005D040 GetText(const JsonValue_140675930& t)
{
    return String_000000014005D040(reinterpret_cast<String_000000014005D040&&>(static_cast<String_140064800&&>(String_140064800(t.GetString()))));
}
static __forceinline void Assign(Text_14058EFF0<0x9B>& tOut, String_000000014005D040&& tText)
{
    reinterpret_cast<String_14007A040&>(tOut).MoveFrom(reinterpret_cast<String_14007A040&>(tText));
}
static __forceinline int ReadInt(const JsonValue_140675930& t, const char* p)
{
    int n = 0;
    const JsonIterator_14058EFF0 it = JsonIterator_14058EFF0(t.FindMember(p).pMember);
    if (it != t.MemberEnd())
        n = it->value.nSize;
    return n;
}

// 0x000000014058EFF0
void sub_000000014058EFF0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_14058EFF0& tComponent = tRegistry.emplace<Component_14058EFF0>(nEntity);
    const JsonIterator_14058EFF0 itTable = Find(tObject, "stateMachineTable");
    if (itTable != End2(tObject))
    {
        tComponent.tItems.Reserve(itTable->value.nSize);
        for (const JsonValue_140675930& tEntry : itTable->value)
        {
            Item_14058EFF0& tItem = tComponent.tItems.Add();
            tItem.nClass = ReadInt(tEntry, "playerClass");
            tItem.nLocation = static_cast<unsigned char>(ReadInt(tEntry, "attachLocation"));
            tItem.nParam = ReadInt(tEntry, "attachLocationParam");
            const JsonIterator_14058EFF0 it = JsonIterator_14058EFF0(tEntry.FindMember("stateMachineFilename").pMember);
            if (it != tEntry.MemberEnd() && it->value.IsString())
                Assign(tItem.sFile, GetText(it->value));
        }
    }
}
