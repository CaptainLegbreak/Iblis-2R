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

enum class BlendFunction_140895930 : unsigned char
{
    None = 0,
    First = 1,
    Second = 2,
    Third = 3
};
struct Component_140895930
{
    float fTime = 0.0f;                     // 0x00
    float fDuration = 1.0f;                 // 0x04
    BlendFunction_140895930 nBlend = BlendFunction_140895930::None;   // 0x08
    bool bDone = false;                     // 0x09
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140895930>
{
public:
    typedef Component_140895930 value_type;
    allocator() {}
    Component_140895930* allocate(size_t n) { return static_cast<Component_140895930*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140895930), alignof(Component_140895930))); }
    void deallocate(Component_140895930* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140895930* std::vector<Component_140895930>::_Umove(Component_140895930* pFirst, Component_140895930* pLast, Component_140895930* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140895930>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

template<> void std::vector<Component_140895930>::_Change_array(Component_140895930* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408463D0
// iblis: differs the standard library's own name for it
// 0x0000000140858110
template Component_140895930* std::vector<Component_140895930>::_Emplace_reallocate<Component_140895930>(Component_140895930* const pWhere, Component_140895930&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140895930>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140895930>();   // 0x000000014051E790
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140895930&>(const operation, const any&, const void*);   // 0x000000014089A370
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140895930>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140895930>::resolve() noexcept;   // 0x0000000140818F20
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140895930;
struct JsonIterator_140895930;
struct JsonValue_140675930
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140895930 FindMember(const char* pName) const;   // 0x0000000140066420
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140895930 MemberEnd() const;
    bool IsUint() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 6) & 1; }
    unsigned int GetUint() const { return nSize; }
};
struct JsonMember_140895930
{
    JsonValue_140675930 name;        // 0x00
    JsonValue_140675930 value;       // 0x10
};
struct JsonIterator_140895930
{
    const JsonMember_140895930* pMember;

    JsonIterator_140895930(const JsonMember_140895930* p) : pMember(p) {}
    const JsonMember_140895930* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140895930 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140895930 JsonValue_140675930::MemberEnd() const { return JsonIterator_140895930(reinterpret_cast<const JsonMember_140895930*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonValue_140675930& tValue) : value(tValue) {}
    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
    JsonIterator_140895930 FindMember(const char* pName) const { return JsonIterator_140895930(value.FindMember(pName).pMember); }
    JsonIterator_140895930 MemberEnd() const { return value.MemberEnd(); }
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930
static __forceinline JsonIterator_140895930 Find(const JsonObject_140675930& t, const char* p) { return JsonIterator_140895930(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_140895930 End(const JsonObject_140675930& t) { return JsonIterator_140895930(reinterpret_cast<const JsonMember_140895930*>(t.value.nMembers & 0xFFFFFFFFFFFF) + t.value.nSize); }
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// 0x0000000140895930
void sub_0000000140895930(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    const JsonObject_140675930 tReader(tObject);
    Component_140895930& tComponent = tRegistry.emplace<Component_140895930>(nEntity);
    sub_0000000140675930(tComponent, tType, tReader);
    const JsonIterator_140895930 it = Find(tObject, "blendFunction");
    if (it != tObject.MemberEnd() && it->value.IsUint())
    {
        const unsigned int nFunction = it->value.GetUint();
        switch (nFunction)
        {
        case 0:
            tComponent.nBlend = BlendFunction_140895930::None;
            break;
        case 1:
            tComponent.nBlend = BlendFunction_140895930::First;
            break;
        case 2:
            tComponent.nBlend = BlendFunction_140895930::Second;
            break;
        case 3:
            tComponent.nBlend = BlendFunction_140895930::Third;
            break;
        default:
            sub_0000000140B57020("EntityContainer", 4, "<>", 0, "ModelFadeInComponent unknown blend function %d", nFunction);
            break;
        }
    }
    else
        tComponent.nBlend = BlendFunction_140895930::None;
}
