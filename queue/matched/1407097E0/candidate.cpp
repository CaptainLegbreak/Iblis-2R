// EnTT 3.6 (MIT): adds an attachment to an entity, fills it from a JSON object (its transform, part and variant) and,
// when it has a name, asks for the resource of that name.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <intrin.h>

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

struct String_1407097E0
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity;    // 0x10
    char aBuffer[0xA0];              // 0x18
};
struct alignas(4) Tag_1407097E0
{
    char c[4];

    __forceinline void Set(const char* s)
    {
        if (!s[0])
        {
            c[0] = ' '; c[1] = ' '; c[2] = ' '; c[3] = ' ';
            return;
        }
        c[0] = s[0];
        if (!s[1])
        {
            c[1] = ' '; c[2] = ' '; c[3] = ' ';
            return;
        }
        c[1] = s[1];
        if (!s[2]) { c[2] = ' '; c[3] = ' '; return; } c[2] = s[2]; c[3] = ' ';
    }
};
struct Matrix_1407097E0
{
    __m128 aRows[4];
};
class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
// A reference as the loader hands it over: the receiver takes the count.
struct Loaded_1407097E0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Loaded_1407097E0(const Loaded_1407097E0& t) : pObject(t.pObject), pRefCount(t.pRefCount) {}
};
// A shared reference to a resource.
struct Handle_1407097E0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1407097E0() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_1407097E0(const Loaded_1407097E0& t) : pObject(t.pObject), pRefCount(t.pRefCount) {}
    __forceinline ~Handle_1407097E0()
    {
        RefCount_0000000140847080* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
    __forceinline Handle_1407097E0& operator=(const Loaded_1407097E0& t)
    {
        Handle_1407097E0 tOld;
        tOld.pRefCount = pRefCount;
        pObject = t.pObject;
        pRefCount = t.pRefCount;
        return *this;
    }
};
struct Component_1407097E0
{
    unsigned char nPart;             // 0x000
    Tag_1407097E0 tVariant;                  // 0x004
    String_1407097E0 tName;                  // 0x008
    char aFirst[0x58];               // 0x0C0
    char aSecond[0x58];              // 0x118
    Matrix_1407097E0 tTransform;             // 0x170
    String_1407097E0 tPath;                  // 0x1B0
    Handle_1407097E0 tResource;              // 0x268
    char aRest[0x18];                // 0x278

    Component_1407097E0() = default;
    Component_1407097E0(const Component_1407097E0& tOther);
    Component_1407097E0(Component_1407097E0&& tOther);
    Component_1407097E0& operator=(const Component_1407097E0& tOther);
    Component_1407097E0& operator=(Component_1407097E0&& tOther);
    ~Component_1407097E0();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1407097E0>
{
public:
    typedef Component_1407097E0 value_type;
    allocator() {}
    Component_1407097E0* allocate(size_t n) { return static_cast<Component_1407097E0*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1407097E0), alignof(Component_1407097E0))); }
    void deallocate(Component_1407097E0* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
struct Element_140578440;
void sub_000000014070A680(void* pUnused, Element_140578440* pSettings);   // 0x000000014070A680
// The game's allocator object isn't used by the constructor call.
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_1407097E0>>::construct<Component_1407097E0>(std::allocator<Component_1407097E0>&, Component_1407097E0* const p)
{
    sub_000000014070A680(nullptr, reinterpret_cast<Element_140578440*>(p));
}
template<> template<> Component_1407097E0* std::vector<Component_1407097E0>::_Emplace_reallocate<>(Component_1407097E0* const pWhere);   // 0x000000014070A790
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1407097E0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1407097E0>();   // 0x000000014058D580
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1407097E0&>(const operation, const any&, const void*);   // 0x000000014070AB50
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1407097E0>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1407097E0>::resolve() noexcept;   // 0x00000001406E7200
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1407097E0;
struct JsonIterator_1407097E0;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1407097E0 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1407097E0 MemberEnd() const;
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
};
struct JsonMember_1407097E0
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_1407097E0
{
    const JsonMember_1407097E0* pMember;

    JsonIterator_1407097E0(const JsonMember_1407097E0* p) : pMember(p) {}
    const JsonMember_1407097E0* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1407097E0 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1407097E0 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_1407097E0(reinterpret_cast<const JsonMember_1407097E0*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_1407097E0 FindMember(const char* pName) const { return JsonIterator_1407097E0(value.FindMember(pName).pMember); }
    JsonIterator_1407097E0 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
Matrix_1407097E0 sub_0000000140709600(const JsonObject_1406E5560& tObject);   // 0x0000000140709600
void sub_0000000140708640(unsigned char* pOut, const char* pName);   // 0x0000000140708640
// iblis: differs its own parameters, a byte to write and the name to look up; the other unit passes them on unseen
String_1407097E0* sub_0000000140111C30(String_1407097E0* pString, const String_1407097E0* pView);   // 0x0000000140111C30
// iblis: differs the same function, seen through the types this unit names
struct Function_1407097E0
{
    unsigned long long aWords[9];
};
Function_1407097E0* sub_000000014057C900(Function_1407097E0* pThis, const Function_1407097E0* pOther);   // 0x000000014057C900
// iblis: differs the same function, seen through the types this unit names
struct LoadRequest_1407097E0;
void sub_0000000140066270(LoadRequest_1407097E0* pThis);   // 0x0000000140066270
// iblis: differs the same function, seen through the types this unit names
// A request to load one file: its path, a priority and what to call once it is loaded.
struct LoadRequest_1407097E0
{
    String_1407097E0 sPath;                  // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1407097E0 tOnLoaded;            // 0xC0

    __forceinline LoadRequest_1407097E0(const String_1407097E0& t)
    {
        sub_0000000140111C30(&sPath, &t);
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline LoadRequest_1407097E0(const LoadRequest_1407097E0& t)
    {
        sub_0000000140111C30(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014057C900(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest_1407097E0() { sub_0000000140066270(this); }
};
Loaded_1407097E0 sub_000000014058AB80(LoadRequest_1407097E0 tRequest, int nMode, int nChannel);   // 0x000000014058AB80
// iblis: differs the same function, seen through the types this unit names
// Taking the request by value lets it go before the result is stored.
static __forceinline Loaded_1407097E0 Load(LoadRequest_1407097E0 tRequest)
{
    return sub_000000014058AB80(tRequest, 1, 4);
}
static __forceinline void StoreM(Component_1407097E0& t, const Matrix_1407097E0& m) { const Matrix_1407097E0 c = m; t.tTransform = c; }

// 0x00000001407097E0
void sub_00000001407097E0(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_1407097E0& tComponent = tRegistry.emplace<Component_1407097E0>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    JsonIterator_1407097E0 it = tObject.FindMember("attachmentTransform");
    if (it != tObject.MemberEnd())
        StoreM(tComponent, sub_0000000140709600(JsonObject_1406E5560(it->value)));
    it = tObject.FindMember("part");
    if (it != tObject.MemberEnd())
        sub_0000000140708640(&tComponent.nPart, it->value.GetString());
    it = tObject.FindMember("variant");
    if (it != tObject.MemberEnd())
        tComponent.tVariant.Set(it->value.GetString());
    if (tComponent.tName.nSize != 0)
        tComponent.tResource = Load(LoadRequest_1407097E0(tComponent.tName));
}
