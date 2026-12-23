// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <new>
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

struct SoundSet_1405FF000
{
    char aData[0x88];
};
struct Component_1405FF000
{
    SoundSet_1405FF000 tNeutral;            // 0x000
    SoundSet_1405FF000 tTown;               // 0x088
    SoundSet_1405FF000 tFrontend;           // 0x110
    SoundSet_1405FF000 tCharacterSelect;    // 0x198
    char aRest[0x30];                // 0x220

    Component_1405FF000() = default;
    Component_1405FF000(const Component_1405FF000& tOther);
    Component_1405FF000(Component_1405FF000&& tOther);
    Component_1405FF000& operator=(const Component_1405FF000& tOther);
    Component_1405FF000& operator=(Component_1405FF000&& tOther);
    ~Component_1405FF000();
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_1405FF000>
{
public:
    typedef Component_1405FF000 value_type;
    allocator() {}
    Component_1405FF000* allocate(size_t n) { return static_cast<Component_1405FF000*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_1405FF000), alignof(Component_1405FF000))); }
    void deallocate(Component_1405FF000* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
struct Settings_140604640;

struct Element_140604640
{
    char aData[0x18];
};

// blz array with room for four elements inline.
struct InlineArray_140604640
{
    Element_140604640* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Element_140604640 aInline[4];               // 0x18

    InlineArray_140604640()
        : pData(aInline), nSize(0), nCapacity(4), bNotOwned(1)
    {
    }
};

struct Range_140604640
{
    InlineArray_140604640 tEntries;             // 0x00
    float fMin1 = 5.0f;                         // 0x78
    float fMax1 = 10.0f;                        // 0x7C
    float fMin2 = 5.0f;                         // 0x80
    float fMax2 = 10.0f;                        // 0x84
};

struct Flags_140604640
{
    bool bFlag = false;                         // 0x00
    int nValue = 0;                             // 0x04
    long long nUnknown;                         // 0x08
};

struct Settings_140604640
{
    Range_140604640 tRange0;                    // 0x000
    Range_140604640 tRange1;                    // 0x088
    Range_140604640 tRange2;                    // 0x110
    Range_140604640 tRange3;                    // 0x198
    int nValue220 = 0;                        // 0x220
    int nIndex = -1;                            // 0x224
    Flags_140604640 tFlags;                     // 0x228
    int nValue238 = 0;                          // 0x238
    int nValue23C = -1;                         // 0x23C
    int nValue240 = -1;                         // 0x240
    int nValue244 = 0;                          // 0x244
    void* pValue248 = nullptr;                  // 0x248
};
// 0x0000000140604640
static __declspec(noinline) void sub_0000000140604640(void* pUnused, Settings_140604640* pSettings)
{
    new (pSettings) Settings_140604640();
}
// The game's allocator object isn't used by the constructor call.
template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<Component_1405FF000>>::construct<Component_1405FF000>(std::allocator<Component_1405FF000>&, Component_1405FF000* const p)
{
    sub_0000000140604640(nullptr, reinterpret_cast<Settings_140604640*>(p));
}
template<> template<> Component_1405FF000* std::vector<Component_1405FF000>::_Emplace_reallocate<>(Component_1405FF000* const pWhere);   // 0x0000000140604870
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_1405FF000>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1405FF000>();   // 0x0000000140593820
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_1405FF000&>(const operation, const any&, const void*);   // 0x00000001406050B0
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_1405FF000>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_1405FF000>::resolve() noexcept;   // 0x0000000140579070
// iblis: differs EnTT's own name for it


// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_1405FF000;
struct JsonIterator_1405FF000;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_1405FF000 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_1405FF000 MemberEnd() const;
};
struct JsonMember_1405FF000
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_1405FF000
{
    const JsonMember_1405FF000* pMember;

    JsonIterator_1405FF000(const JsonMember_1405FF000* p) : pMember(p) {}
    const JsonMember_1405FF000* operator->() const { return pMember; }
    bool operator!=(JsonIterator_1405FF000 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_1405FF000 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_1405FF000(reinterpret_cast<const JsonMember_1405FF000*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_1405FF000 FindMember(const char* pName) const { return JsonIterator_1405FF000(value.FindMember(pName).pMember); }
    JsonIterator_1405FF000 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
void sub_00000001405FF2B0(SoundSet_1405FF000* pSet, const JsonObject_1406E5560& tObject);   // 0x00000001405FF2B0

static __forceinline Component_1405FF000& Add(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    Component_1405FF000& tComponent = tRegistry.emplace<Component_1405FF000>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
static __forceinline Component_1405FF000& Add2(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, JsonObject_1406E5560 tObject)
{
    Component_1405FF000& tComponent = tRegistry.emplace<Component_1405FF000>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
template <class T> static __forceinline T& Add3(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, JsonObject_1406E5560 tObject)
{
    auto&& tComponent = tRegistry.emplace<T>(nEntity);
    entt::meta_handle tHandle(tComponent);
    sub_00000001406E5560(tHandle, tType, tObject);
    return tComponent;
}

// 0x00000001405FF000
void sub_00000001405FF000(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_1405FF000& tComponent = tRegistry.emplace<Component_1405FF000>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    JsonIterator_1405FF000 it = tObject.FindMember("neutralSet");
    if (it != tObject.MemberEnd())
        sub_00000001405FF2B0(&tComponent.tNeutral, JsonObject_1406E5560(it->value));
    it = tObject.FindMember("townNeutralSet");
    if (it != tObject.MemberEnd())
        sub_00000001405FF2B0(&tComponent.tTown, JsonObject_1406E5560(it->value));
    it = tObject.FindMember("frontendSet");
    if (it != tObject.MemberEnd())
        sub_00000001405FF2B0(&tComponent.tFrontend, JsonObject_1406E5560(it->value));
    it = tObject.FindMember("characterSelectSet");
    if (it != tObject.MemberEnd())
        sub_00000001405FF2B0(&tComponent.tCharacterSelect, JsonObject_1406E5560(it->value));
}
