// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <new>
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

struct SoundSet_140590160
{
    char aData[0x88];
};
struct Component_140590160
{
    SoundSet_140590160 tNeutral;            // 0x000
    SoundSet_140590160 tTown;               // 0x088
    SoundSet_140590160 tFrontend;           // 0x110
    SoundSet_140590160 tCharacterSelect;    // 0x198
    char aRest[0x30];                // 0x220

    Component_140590160() = default;
    Component_140590160(const Component_140590160& tOther);
    Component_140590160(Component_140590160&& tOther);
    Component_140590160& operator=(const Component_140590160& tOther);
    Component_140590160& operator=(Component_140590160&& tOther);
    ~Component_140590160();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140590160>
{
public:
    typedef Component_140590160 value_type;
    allocator() {}
    Component_140590160* allocate(size_t n) { return static_cast<Component_140590160*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140590160), alignof(Component_140590160))); }
    void deallocate(Component_140590160* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
struct Settings_140595770;

struct Element_140595770
{
    char aData[0x18];
};

// blz array with room for four elements inline.
struct InlineArray_140595770
{
    Element_140595770* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Element_140595770 aInline[4];               // 0x18

    InlineArray_140595770()
        : pData(aInline), nSize(0), nCapacity(4), bNotOwned(1)
    {
    }
};

struct Range_140595770
{
    InlineArray_140595770 tEntries;             // 0x00
    float fMin1 = 5.0f;                         // 0x78
    float fMax1 = 10.0f;                        // 0x7C
    float fMin2 = 5.0f;                         // 0x80
    float fMax2 = 10.0f;                        // 0x84
};

struct Flags_140595770
{
    bool bFlag = false;                         // 0x00
    int nValue = 0;                             // 0x04
    long long nUnknown;                         // 0x08
};

struct Settings_140595770
{
    Range_140595770 tRange0;                    // 0x000
    Range_140595770 tRange1;                    // 0x088
    Range_140595770 tRange2;                    // 0x110
    Range_140595770 tRange3;                    // 0x198
    int nValue220 = 0;                        // 0x220
    int nIndex = -1;                            // 0x224
    Flags_140595770 tFlags;                     // 0x228
    int nValue238 = 0;                          // 0x238
    int nValue23C = -1;                         // 0x23C
    int nValue240 = -1;                         // 0x240
    int nValue244 = 0;                          // 0x244
    void* pValue248 = nullptr;                  // 0x248
};
// 0x0000000140595770
static __declspec(noinline) void sub_0000000140595770(void* pUnused, Settings_140595770* pSettings)
{
    new (pSettings) Settings_140595770();
}
// The game's allocator object isn't used by the constructor call.
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_140590160>>::construct<Component_140590160>(std::allocator<Component_140590160>&, Component_140590160* const p)
{
    sub_0000000140595770(nullptr, reinterpret_cast<Settings_140595770*>(p));
}
template<> template<> Component_140590160* std::vector<Component_140590160>::_Emplace_reallocate<>(Component_140590160* const pWhere);   // 0x00000001405959A0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140590160>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140590160>();   // 0x0000000140524E90
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140590160&>(const operation, const any&, const void*);   // 0x00000001405961E0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140590160>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140590160>::resolve() noexcept;   // 0x000000014050A660
// iblis: differs EnTT's own name for it


// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140590160;
struct JsonIterator_140590160;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140590160 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140590160 MemberEnd() const;
};
struct JsonMember_140590160
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140590160
{
    const JsonMember_140590160* pMember;

    JsonIterator_140590160(const JsonMember_140590160* p) : pMember(p) {}
    const JsonMember_140590160* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140590160 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140590160 JsonValue_140675930::MemberEnd() const { return JsonIterator_140590160(reinterpret_cast<const JsonMember_140590160*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140590160 FindMember(const char* pName) const { return JsonIterator_140590160(value.FindMember(pName).pMember); }
    JsonIterator_140590160 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
void sub_0000000140590410(SoundSet_140590160* pSet, const JsonObject_140675930& tObject);   // 0x0000000140590410

static __forceinline Component_140590160& Add(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140590160& tComponent = tRegistry.emplace<Component_140590160>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
static __forceinline Component_140590160& Add2(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, JsonObject_140675930 tObject)
{
    Component_140590160& tComponent = tRegistry.emplace<Component_140590160>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
template <class T> static __forceinline T& Add3(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, JsonObject_140675930 tObject)
{
    auto&& tComponent = tRegistry.emplace<T>(nEntity);
    entt::meta_handle tHandle(tComponent);
    sub_0000000140675930(tHandle, tType, tObject);
    return tComponent;
}

// 0x0000000140590160
void sub_0000000140590160(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    const JsonObject_140675930 tReader(tObject);
    Component_140590160& tComponent = tRegistry.emplace<Component_140590160>(nEntity);
    sub_0000000140675930(tComponent, tType, tReader);
    JsonIterator_140590160 it = tObject.FindMember("neutralSet");
    if (it != tObject.MemberEnd())
        sub_0000000140590410(&tComponent.tNeutral, JsonObject_140675930(it->value));
    it = tObject.FindMember("townNeutralSet");
    if (it != tObject.MemberEnd())
        sub_0000000140590410(&tComponent.tTown, JsonObject_140675930(it->value));
    it = tObject.FindMember("frontendSet");
    if (it != tObject.MemberEnd())
        sub_0000000140590410(&tComponent.tFrontend, JsonObject_140675930(it->value));
    it = tObject.FindMember("characterSelectSet");
    if (it != tObject.MemberEnd())
        sub_0000000140590410(&tComponent.tCharacterSelect, JsonObject_140675930(it->value));
}
