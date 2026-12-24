// EnTT 3.6 (MIT): adds an entity's list of effect files, read from its JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <type_traits>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14069DD10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA0];                     // 0x18

    String_14069DD10(String_14069DD10&& other);   // 0x000000014025D300
    // iblis: differs its move constructor; verified as a function returning the element
    __forceinline ~String_14069DD10()
    {
        if (!bLocal)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Path_14069DD10 : String_14069DD10
{
    Path_14069DD10(const char* pText);   // 0x0000000140064800
    __forceinline Path_14069DD10(Path_14069DD10&& other) : String_14069DD10(static_cast<String_14069DD10&&>(other)) {}
};
// An array with room for sixteen of them; the capacity's top bit marks that this room is in use.
struct Paths_14069DD10
{
    Path_14069DD10* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aRoom[16 * sizeof(Path_14069DD10)];   // 0x18

    __forceinline Paths_14069DD10()
    {
        nSize = 0;
        pData = reinterpret_cast<Path_14069DD10*>(aRoom);
        nCapacity = 16;
        bLocal = 1;
    }
    Paths_14069DD10(Paths_14069DD10&& other);   // 0x000000014069F1D0
    Paths_14069DD10& operator=(Paths_14069DD10&& other);
    ~Paths_14069DD10();   // 0x0000000140077270
    void Reserve(unsigned long long nRequired);   // 0x00000001404C6D40
    __forceinline void Add(Path_14069DD10&& tNew)
    {
        const unsigned long long nIndex = &tNew - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Path_14069DD10* const pNew = pData + nSize;
        new (static_cast<void*>(pNew)) Path_14069DD10(static_cast<Path_14069DD10&&>(nIndex < nSize ? pData[nIndex] : tNew));
        ++nSize;
    }
};
struct Component_14069DD10
{
    Paths_14069DD10 tFiles;
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14069DD10>
{
public:
    typedef Component_14069DD10 value_type;
    allocator() {}
    Component_14069DD10* allocate(size_t n) { return static_cast<Component_14069DD10*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_14069DD10), alignof(Component_14069DD10))); }
    void deallocate(Component_14069DD10* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_14069DD10>::push_back(Component_14069DD10&& tValue);   // 0x00000001406A01E0
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14069DD10>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14069DD10>();   // 0x000000014069F980
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14069DD10&>(const operation, const any&, const void*);   // 0x00000001406A1850
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14069DD10>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14069DD10>::resolve() noexcept;   // 0x00000001406A0F70
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_14069DD10;
struct JsonIterator_14069DD10;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_14069DD10 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_14069DD10 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 10) & 1; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonMember_14069DD10* Members() const { return reinterpret_cast<const JsonMember_14069DD10*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* begin() const { return reinterpret_cast<const JsonValue_140675930*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_140675930* end() const { return begin() + nSize; }
};
struct JsonMember_14069DD10
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_14069DD10
{
    const JsonMember_14069DD10* pMember;

    JsonIterator_14069DD10(const JsonMember_14069DD10* p) : pMember(p) {}
    const JsonMember_14069DD10* operator->() const { return pMember; }
    bool operator!=(JsonIterator_14069DD10 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_14069DD10 JsonValue_140675930::MemberEnd() const { return JsonIterator_14069DD10(reinterpret_cast<const JsonMember_14069DD10*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_14069DD10 FindMember(const char* pName) const { return JsonIterator_14069DD10(value.FindMember(pName).pMember); }
    JsonIterator_14069DD10 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
static __forceinline JsonIterator_14069DD10 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_14069DD10(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_14069DD10 End(const JsonObject_140675930& t) { return JsonIterator_14069DD10(t.value.Members() + t.value.nSize); }
static __forceinline JsonIterator_14069DD10 End2(const JsonObject_140675930 t) { return t.MemberEnd(); }

// 0x000000014069DD10
void sub_000000014069DD10(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    const JsonObject_140675930 tReader(tObject);
    Component_14069DD10& tComponent = tRegistry.emplace<Component_14069DD10>(nEntity);
    sub_0000000140675930(tComponent, tType, tReader);
    const JsonIterator_14069DD10 itFiles = Find(tObject, "vfx");
    if (itFiles != End(tObject) && itFiles->value.IsArray())
    {
        for (const JsonValue_140675930& tFile : itFiles->value)
        {
            if (!tFile.IsObject())
                continue;
            const JsonIterator_14069DD10 it = JsonIterator_14069DD10(tFile.FindMember("filename").pMember);
            if (it != tFile.MemberEnd() && it->value.IsString())
            {
                Path_14069DD10 tPath(it->value.GetString());
                tComponent.tFiles.Add(static_cast<Path_14069DD10&&>(tPath));
            }
        }
    }
}
