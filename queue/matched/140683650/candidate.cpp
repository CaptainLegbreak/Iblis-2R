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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with its buffer inside it; the capacity's high bit marks the inline buffer.
struct String_140683650
{
    char* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    long long nCapacity;             // 0x10 (top bit: the inline buffer)
    char aBuffer[0x30];              // 0x18

    String_140683650()
    {
        nSize = 0; pData = aBuffer; nCapacity = (long long)0x800000000000002full; aBuffer[0] = 0;
    }
    String_140683650(String_140683650&& tOther);   // 0x0000000140172BD0
    String_140683650& operator=(String_140683650&& tOther);
    ~String_140683650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Vector3_140683650 { float x, y, z; };
struct Component_140683650
{
    String_140683650 sName;          // 0x00
    Vector3_140683650 tFirst;        // 0x48
    Vector3_140683650 tSecond;       // 0x54
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140683650>
{
public:
    typedef Component_140683650 value_type;
    allocator() {}
    Component_140683650* allocate(size_t n) { return static_cast<Component_140683650*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140683650), alignof(Component_140683650))); }
    void deallocate(Component_140683650* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> Component_140683650* std::vector<Component_140683650>::_Emplace_reallocate<Component_140683650>(Component_140683650* const pWhere, Component_140683650&& tValue);   // 0x000000014068C410
// iblis: differs the standard library's own name for it


template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140683650>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140683650>();   // 0x0000000140536950
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140683650&>(const operation, const any&, const void*);   // 0x0000000140690C80
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140683650>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140683650>::resolve() noexcept;   // 0x0000000140676E60
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140683650
Component_140683650& sub_0000000140683650(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140683650& tComponent = tRegistry.emplace<Component_140683650>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
