// EnTT 3.6 (MIT): adds an entity's list of effect files, read from its JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <type_traits>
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
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14070DA10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0xA0];                     // 0x18

    String_14070DA10(String_14070DA10&& other);   // 0x00000001402A5050
    // iblis: differs its move constructor; verified as a function returning the element
    __forceinline ~String_14070DA10()
    {
        if (!bLocal)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Path_14070DA10 : String_14070DA10
{
    Path_14070DA10(const char* pText);   // 0x0000000140069D50
    __forceinline Path_14070DA10(Path_14070DA10&& other) : String_14070DA10(static_cast<String_14070DA10&&>(other)) {}
};
// An array with room for sixteen of them; the capacity's top bit marks that this room is in use.
struct Paths_14070DA10
{
    Path_14070DA10* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aRoom[16 * sizeof(Path_14070DA10)];   // 0x18

    __forceinline Paths_14070DA10()
    {
        nSize = 0;
        pData = reinterpret_cast<Path_14070DA10*>(aRoom);
        nCapacity = 16;
        bLocal = 1;
    }
    Paths_14070DA10(Paths_14070DA10&& other);   // 0x000000014070EED0
    Paths_14070DA10& operator=(Paths_14070DA10&& other);
    ~Paths_14070DA10();   // 0x0000000140085F80
    void Reserve(unsigned long long nRequired);   // 0x00000001405355E0
    __forceinline void Add(Path_14070DA10&& tNew)
    {
        const unsigned long long nIndex = &tNew - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Path_14070DA10* const pNew = pData + nSize;
        new (static_cast<void*>(pNew)) Path_14070DA10(static_cast<Path_14070DA10&&>(nIndex < nSize ? pData[nIndex] : tNew));
        ++nSize;
    }
};
struct Component_14070DA10
{
    Paths_14070DA10 tFiles;
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_14070DA10>
{
public:
    typedef Component_14070DA10 value_type;
    allocator() {}
    Component_14070DA10* allocate(size_t n) { return static_cast<Component_14070DA10*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_14070DA10), alignof(Component_14070DA10))); }
    void deallocate(Component_14070DA10* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> void std::vector<Component_14070DA10>::push_back(Component_14070DA10&& tValue);   // 0x000000014070FEE0
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_14070DA10>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14070DA10>();   // 0x000000014070F680
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_14070DA10&>(const operation, const any&, const void*);   // 0x0000000140711550
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_14070DA10>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_14070DA10>::resolve() noexcept;   // 0x0000000140710C70
// iblis: differs EnTT's own name for it
// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_14070DA10;
struct JsonIterator_14070DA10;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_14070DA10 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_14070DA10 MemberEnd() const;
    bool IsObject() const { return reinterpret_cast<const unsigned short*>(this)[7] == 3; }
    bool IsArray() const { return reinterpret_cast<const unsigned short*>(this)[7] == 4; }
    bool IsString() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 10) & 1; }
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonMember_14070DA10* Members() const { return reinterpret_cast<const JsonMember_14070DA10*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* begin() const { return reinterpret_cast<const JsonValue_1406E5560*>(nMembers & 0xFFFFFFFFFFFF); }
    const JsonValue_1406E5560* end() const { return begin() + nSize; }
};
struct JsonMember_14070DA10
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_14070DA10
{
    const JsonMember_14070DA10* pMember;

    JsonIterator_14070DA10(const JsonMember_14070DA10* p) : pMember(p) {}
    const JsonMember_14070DA10* operator->() const { return pMember; }
    bool operator!=(JsonIterator_14070DA10 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_14070DA10 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_14070DA10(reinterpret_cast<const JsonMember_14070DA10*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_14070DA10 FindMember(const char* pName) const { return JsonIterator_14070DA10(value.FindMember(pName).pMember); }
    JsonIterator_14070DA10 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
static __forceinline JsonIterator_14070DA10 Find(const JsonObject_1406E5560& t, const char* p) { return JsonIterator_14070DA10(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_14070DA10 End(const JsonObject_1406E5560& t) { return JsonIterator_14070DA10(t.value.Members() + t.value.nSize); }
static __forceinline JsonIterator_14070DA10 End2(const JsonObject_1406E5560 t) { return t.MemberEnd(); }

// 0x000000014070DA10
void sub_000000014070DA10(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_14070DA10& tComponent = tRegistry.emplace<Component_14070DA10>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    const JsonIterator_14070DA10 itFiles = Find(tObject, "vfx");
    if (itFiles != End(tObject) && itFiles->value.IsArray())
    {
        for (const JsonValue_1406E5560& tFile : itFiles->value)
        {
            if (!tFile.IsObject())
                continue;
            const JsonIterator_14070DA10 it = JsonIterator_14070DA10(tFile.FindMember("filename").pMember);
            if (it != tFile.MemberEnd() && it->value.IsString())
            {
                Path_14070DA10 tPath(it->value.GetString());
                tComponent.tFiles.Add(static_cast<Path_14070DA10&&>(tPath));
            }
        }
    }
}
