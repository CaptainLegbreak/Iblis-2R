// EnTT 3.6 (MIT): adds an attachment to an entity, fills it from a JSON object (its transform, part and variant) and,
// when it has a name, asks for the resource of that name.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <intrin.h>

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

struct String_140699B90
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity;    // 0x10
    char aBuffer[0xA0];              // 0x18
};
struct alignas(4) Tag_140699B90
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
struct Matrix_140699B90
{
    __m128 aRows[4];
};
class RefCount_00000001407D5F40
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
struct Loaded_140699B90
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Loaded_140699B90(const Loaded_140699B90& t) : pObject(t.pObject), pRefCount(t.pRefCount) {}
};
// A shared reference to a resource.
struct Handle_140699B90
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_140699B90() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_140699B90(const Loaded_140699B90& t) : pObject(t.pObject), pRefCount(t.pRefCount) {}
    __forceinline ~Handle_140699B90()
    {
        RefCount_00000001407D5F40* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
    __forceinline Handle_140699B90& operator=(const Loaded_140699B90& t)
    {
        Handle_140699B90 tOld;
        tOld.pRefCount = pRefCount;
        pObject = t.pObject;
        pRefCount = t.pRefCount;
        return *this;
    }
};
struct Component_140699B90
{
    unsigned char nPart;             // 0x000
    Tag_140699B90 tVariant;                  // 0x004
    String_140699B90 tName;                  // 0x008
    char aFirst[0x58];               // 0x0C0
    char aSecond[0x58];              // 0x118
    Matrix_140699B90 tTransform;             // 0x170
    String_140699B90 tPath;                  // 0x1B0
    Handle_140699B90 tResource;              // 0x268
    char aRest[0x18];                // 0x278

    Component_140699B90() = default;
    Component_140699B90(const Component_140699B90& tOther);
    Component_140699B90(Component_140699B90&& tOther);
    Component_140699B90& operator=(const Component_140699B90& tOther);
    Component_140699B90& operator=(Component_140699B90&& tOther);
    ~Component_140699B90();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140699B90>
{
public:
    typedef Component_140699B90 value_type;
    allocator() {}
    Component_140699B90* allocate(size_t n) { return static_cast<Component_140699B90*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140699B90), alignof(Component_140699B90))); }
    void deallocate(Component_140699B90* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
struct Element_140509A30;
void sub_000000014069AA30(void* pUnused, Element_140509A30* pSettings);   // 0x000000014069AA30
// The game's allocator object isn't used by the constructor call.
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_140699B90>>::construct<Component_140699B90>(std::allocator<Component_140699B90>&, Component_140699B90* const p)
{
    sub_000000014069AA30(nullptr, reinterpret_cast<Element_140509A30*>(p));
}
template<> template<> Component_140699B90* std::vector<Component_140699B90>::_Emplace_reallocate<>(Component_140699B90* const pWhere);   // 0x000000014069AB40
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140699B90>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140699B90>();   // 0x000000014051EBB0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140699B90&>(const operation, const any&, const void*);   // 0x000000014069AF00
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140699B90>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140699B90>::resolve() noexcept;   // 0x00000001406775D0
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140699B90;
struct JsonIterator_140699B90;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140699B90 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140699B90 MemberEnd() const;
    const char* GetString() const { return (reinterpret_cast<const unsigned short*>(this)[7] & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(nMembers & 0xFFFFFFFFFFFF); }
};
struct JsonMember_140699B90
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140699B90
{
    const JsonMember_140699B90* pMember;

    JsonIterator_140699B90(const JsonMember_140699B90* p) : pMember(p) {}
    const JsonMember_140699B90* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140699B90 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140699B90 JsonValue_140675930::MemberEnd() const { return JsonIterator_140699B90(reinterpret_cast<const JsonMember_140699B90*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140699B90 FindMember(const char* pName) const { return JsonIterator_140699B90(value.FindMember(pName).pMember); }
    JsonIterator_140699B90 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
Matrix_140699B90 sub_00000001406999B0(const JsonObject_140675930& tObject);   // 0x00000001406999B0
void sub_00000001406989F0(unsigned char* pOut, const char* pName);   // 0x00000001406989F0
// iblis: differs its own parameters, a byte to write and the name to look up; the other unit passes them on unseen
String_140699B90* sub_00000001400F2880(String_140699B90* pString, const String_140699B90* pView);   // 0x00000001400F2880
// iblis: differs the same function, seen through the types this unit names
struct Function_140699B90
{
    unsigned long long aWords[9];
};
Function_140699B90* sub_000000014050DEF0(Function_140699B90* pThis, const Function_140699B90* pOther);   // 0x000000014050DEF0
// iblis: differs the same function, seen through the types this unit names
struct LoadRequest_140699B90;
void sub_0000000140061370(LoadRequest_140699B90* pThis);   // 0x0000000140061370
// iblis: differs the same function, seen through the types this unit names
// A request to load one file: its path, a priority and what to call once it is loaded.
struct LoadRequest_140699B90
{
    String_140699B90 sPath;                  // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140699B90 tOnLoaded;            // 0xC0

    __forceinline LoadRequest_140699B90(const String_140699B90& t)
    {
        sub_00000001400F2880(&sPath, &t);
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline LoadRequest_140699B90(const LoadRequest_140699B90& t)
    {
        sub_00000001400F2880(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014050DEF0(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest_140699B90() { sub_0000000140061370(this); }
};
Loaded_140699B90 sub_000000014051C170(LoadRequest_140699B90 tRequest, int nMode, int nChannel);   // 0x000000014051C170
// iblis: differs the same function, seen through the types this unit names
// Taking the request by value lets it go before the result is stored.
static __forceinline Loaded_140699B90 Load(LoadRequest_140699B90 tRequest)
{
    return sub_000000014051C170(tRequest, 1, 4);
}
static __forceinline void StoreM(Component_140699B90& t, const Matrix_140699B90& m) { const Matrix_140699B90 c = m; t.tTransform = c; }

// 0x0000000140699B90
void sub_0000000140699B90(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    const JsonObject_140675930 tReader(tObject);
    Component_140699B90& tComponent = tRegistry.emplace<Component_140699B90>(nEntity);
    sub_0000000140675930(tComponent, tType, tReader);
    JsonIterator_140699B90 it = tObject.FindMember("attachmentTransform");
    if (it != tObject.MemberEnd())
        StoreM(tComponent, sub_00000001406999B0(JsonObject_140675930(it->value)));
    it = tObject.FindMember("part");
    if (it != tObject.MemberEnd())
        sub_00000001406989F0(&tComponent.nPart, it->value.GetString());
    it = tObject.FindMember("variant");
    if (it != tObject.MemberEnd())
        tComponent.tVariant.Set(it->value.GetString());
    if (tComponent.tName.nSize != 0)
        tComponent.tResource = Load(LoadRequest_140699B90(tComponent.tName));
}
