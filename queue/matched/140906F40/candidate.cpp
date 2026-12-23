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

enum class BlendFunction_140906F40 : unsigned char
{
    None = 0,
    First = 1,
    Second = 2,
    Third = 3
};
struct Component_140906F40
{
    float fTime = 0.0f;                     // 0x00
    float fDuration = 1.0f;                 // 0x04
    BlendFunction_140906F40 nBlend = BlendFunction_140906F40::None;   // 0x08
    bool bDone = false;                     // 0x09
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140906F40>
{
public:
    typedef Component_140906F40 value_type;
    allocator() {}
    Component_140906F40* allocate(size_t n) { return static_cast<Component_140906F40*>(sub_00000001406DC3E0()->Allocate(n * sizeof(Component_140906F40), alignof(Component_140906F40))); }
    void deallocate(Component_140906F40* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.
// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline Component_140906F40* std::vector<Component_140906F40>::_Umove(Component_140906F40* pFirst, Component_140906F40* pLast, Component_140906F40* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<Component_140906F40>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

template<> void std::vector<Component_140906F40>::_Change_array(Component_140906F40* const pNew, const size_t nSize, const size_t nCapacity);   // 0x00000001408B7850
// iblis: differs the standard library's own name for it
// 0x00000001408C9610
template Component_140906F40* std::vector<Component_140906F40>::_Emplace_reallocate<Component_140906F40>(Component_140906F40* const pWhere, Component_140906F40&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140906F40>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140906F40>();   // 0x000000014058D160
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140906F40&>(const operation, const any&, const void*);   // 0x000000014090BB50
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140906F40>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140906F40>::resolve() noexcept;   // 0x000000014088A2C0
// iblis: differs EnTT's own name for it

// RapidJSON (MIT): a value is 16 bytes; the pointers in it keep their type in the upper 16 bits.
struct JsonMember_140906F40;
struct JsonIterator_140906F40;
struct JsonValue_1406E5560
{
    unsigned int nSize;              // 0x00
    unsigned int nCapacity;          // 0x04
    unsigned long long nMembers;     // 0x08

    JsonIterator_140906F40 FindMember(const char* pName) const;   // 0x0000000140069470
    // iblis: differs RapidJSON's own name for it
    JsonIterator_140906F40 MemberEnd() const;
    bool IsUint() const { return (reinterpret_cast<const unsigned short*>(this)[7] >> 6) & 1; }
    unsigned int GetUint() const { return nSize; }
};
struct JsonMember_140906F40
{
    JsonValue_1406E5560 name;        // 0x00
    JsonValue_1406E5560 value;       // 0x10
};
struct JsonIterator_140906F40
{
    const JsonMember_140906F40* pMember;

    JsonIterator_140906F40(const JsonMember_140906F40* p) : pMember(p) {}
    const JsonMember_140906F40* operator->() const { return pMember; }
    bool operator!=(JsonIterator_140906F40 tOther) const { return pMember != tOther.pMember; }
};
__forceinline JsonIterator_140906F40 JsonValue_1406E5560::MemberEnd() const { return JsonIterator_140906F40(reinterpret_cast<const JsonMember_140906F40*>(nMembers & 0xFFFFFFFFFFFF) + nSize); }
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonValue_1406E5560& tValue) : value(tValue) {}
    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
    JsonIterator_140906F40 FindMember(const char* pName) const { return JsonIterator_140906F40(value.FindMember(pName).pMember); }
    JsonIterator_140906F40 MemberEnd() const { return value.MemberEnd(); }
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560
static __forceinline JsonIterator_140906F40 Find(const JsonObject_1406E5560& t, const char* p) { return JsonIterator_140906F40(t.value.FindMember(p).pMember); }
static __forceinline JsonIterator_140906F40 End(const JsonObject_1406E5560& t) { return JsonIterator_140906F40(reinterpret_cast<const JsonMember_140906F40*>(t.value.nMembers & 0xFFFFFFFFFFFF) + t.value.nSize); }
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// 0x0000000140906F40
void sub_0000000140906F40(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    const JsonObject_1406E5560 tReader(tObject);
    Component_140906F40& tComponent = tRegistry.emplace<Component_140906F40>(nEntity);
    sub_00000001406E5560(tComponent, tType, tReader);
    const JsonIterator_140906F40 it = Find(tObject, "blendFunction");
    if (it != tObject.MemberEnd() && it->value.IsUint())
    {
        const unsigned int nFunction = it->value.GetUint();
        switch (nFunction)
        {
        case 0:
            tComponent.nBlend = BlendFunction_140906F40::None;
            break;
        case 1:
            tComponent.nBlend = BlendFunction_140906F40::First;
            break;
        case 2:
            tComponent.nBlend = BlendFunction_140906F40::Second;
            break;
        case 3:
            tComponent.nBlend = BlendFunction_140906F40::Third;
            break;
        default:
            sub_0000000140BD1C10("EntityContainer", 4, "<>", 0, "ModelFadeInComponent unknown blend function %d", nFunction);
            break;
        }
    }
    else
        tComponent.nBlend = BlendFunction_140906F40::None;
}
