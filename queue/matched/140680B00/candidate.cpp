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

struct Component_140680B00
{
    unsigned int nHash = 0x811C9DC5; // 0x00: the FNV hash of an empty name
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Component_140680B00>
{
public:
    typedef Component_140680B00 value_type;
    allocator() {}
    Component_140680B00* allocate(size_t n) { return static_cast<Component_140680B00*>(sub_000000014066C7B0()->Allocate(n * sizeof(Component_140680B00), alignof(Component_140680B00))); }
    void deallocate(Component_140680B00* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> [[noreturn]] void std::vector<Component_140680B00>::_Xlength();   // 0x0000000140177220
// iblis: differs the standard library's own name for it

template<> __forceinline void std::vector<Component_140680B00>::_Change_array(Component_140680B00* const pNew, const size_t nSize, const size_t nCapacity)
{
    Component_140680B00*& pFirst = _Mypair._Myval2._Myfirst;
    Component_140680B00*& pLast = _Mypair._Myval2._Mylast;
    Component_140680B00*& pEnd = _Mypair._Myval2._Myend;
    if (pFirst)
    {
        _Destroy(pFirst, pLast);
        _Getal().deallocate(pFirst, static_cast<size_t>(pEnd - pFirst));
    }
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nCapacity;
}
// The library's own body, written out so that it can be forced inline as in the original.
template<> template<> __forceinline Component_140680B00* std::vector<Component_140680B00>::_Emplace_reallocate<Component_140680B00>(Component_140680B00* const pWhere, Component_140680B00&& tValue)
{
    Component_140680B00*& pFirst = _Mypair._Myval2._Myfirst;
    Component_140680B00*& pLast = _Mypair._Myval2._Mylast;
    const size_t nWhere = static_cast<size_t>(pWhere - pFirst);
    const size_t nOldSize = static_cast<size_t>(pLast - pFirst);
    if (nOldSize == max_size())
        _Xlength();
    const size_t nNewSize = nOldSize + 1;
    const size_t nNewCapacity = _Calculate_growth(nNewSize);
    Component_140680B00* const pNew = _Getal().allocate(nNewCapacity);
    std::allocator_traits<std::allocator<Component_140680B00>>::construct(_Getal(), pNew + nWhere, std::move(tValue));
    if (pWhere == pLast)
        _Umove_if_noexcept(pFirst, pLast, pNew);
    else
    {
        _Umove(pFirst, pWhere, pNew);
        _Umove(pWhere, pLast, pNew + nWhere + 1);
    }
    _Change_array(pNew, nNewSize, nNewCapacity);
    return pNew + nWhere;
}

template decltype(auto)
// 0x000000014052E290
std::vector<Component_140680B00>::emplace_back<Component_140680B00>(Component_140680B00&& tValue);

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140680B00>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140680B00>();   // 0x00000001406880C0
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<Component_140680B00&>(const operation, const any&, const void*);   // 0x0000000140690650
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<Component_140680B00>(const operation, const any&, void*);   // 0x0000000140063C80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Component_140680B00>::resolve() noexcept;   // 0x00000001406773B0
// iblis: differs EnTT's own name for it

struct JsonValue_140675930;
// rapidjson::GenericObject
struct JsonObject_140675930
{
    const JsonValue_140675930& value;

    JsonObject_140675930(const JsonObject_140675930& other) : value(other.value) {}
};
void sub_0000000140675930(entt::meta_handle instance, entt::meta_type type, JsonObject_140675930 object);   // 0x0000000140675930

// 0x0000000140680B00
Component_140680B00& sub_0000000140680B00(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_140675930& tObject)
{
    Component_140680B00& tComponent = tRegistry.emplace<Component_140680B00>(nEntity);
    sub_0000000140675930(tComponent, tType, tObject);
    return tComponent;
}
