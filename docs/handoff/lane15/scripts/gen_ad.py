"""gen_ad.py: units for the functions that add a component to an entity and fill it from JSON, and for the growth of the
component's vector.  growth(va, E, src) / adder(va, E, src, assure, growth_va, store, desc)"""
import where
ALLOC='''// The game's allocator object: Allocate is its second function, Free its fifth.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

'''
VEC='''// The standard allocator with the game's memory behind it.
template <>
class std::allocator<{E}>
{
public:
    typedef {E} value_type;
    allocator() {}
    {E}* allocate(size_t n) { return static_cast<{E}*>(sub_00000001406DC3E0()->Allocate(n * sizeof({E}), alignof({E}))); }
    void deallocate({E}* p, size_t) { if (p) sub_00000001406DC3E0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
'''
GROW='''// Inlined at both calls in the original; the compiler's own choice here is a call.
template<> __forceinline {E}* std::vector<{E}>::_Umove({E}* pFirst, {E}* pLast, {E}* pTo)
{
    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());
}
template<> [[noreturn]] void std::vector<{E}>::_Xlength();   // 0x00000001401B4B70
// iblis: differs the standard library's own name for it

{C}// {G}
template {E}* std::vector<{E}>::_Emplace_reallocate<{E}>({E}* const pWhere, {E}&& tValue);
'''
def h(v): return '0x%016X'%v
def growth(va,E,src,inc=''):
    return ('''// Microsoft's std::vector<T>::_Emplace_reallocate, with the game's allocator: grows the vector and puts the new element in place.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
'''+inc+'\n'+ALLOC+src+VEC+GROW).replace('{E}',E).replace('{G}',h(va)).replace('{C}','')
def adder(va,E,src,assure,gva,store,desc,inc='',reader=None,body=True,grow_decl=None):
    t='''// EnTT 3.6 (MIT): adds a component to an entity and fills its reflected members from a JSON object.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
'''+inc+'\n'+ALLOC+src+VEC
    if body: t+=GROW.replace('{C}','// Its body stands here so that the compiler knows what the growth does with its argument, as the linker did.\n')
    else: t+=grow_decl
    t+='''
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, {E}>::storage_type* entt::basic_registry<entt::entity>::assure<{E}>();   // {A}
// iblis: differs EnTT's own name for it
template<> const void* entt::any::basic_vtable<{E}&>(const operation, const any&, const void*);   // {S}
// iblis: differs EnTT's own name for it
template<> void entt::meta_any::basic_vtable<{E}>(const operation, const any&, void*);   // 0x000000014005F410
template<> entt::internal::meta_type_node* entt::internal::meta_node<{E}>::resolve() noexcept;   // {D}
// iblis: differs EnTT's own name for it

struct JsonValue_1406E5560;
// rapidjson::GenericObject
struct JsonObject_1406E5560
{
    const JsonValue_1406E5560& value;

    JsonObject_1406E5560(const JsonObject_1406E5560& other) : value(other.value) {}
};
void sub_00000001406E5560(entt::meta_handle instance, entt::meta_type type, JsonObject_1406E5560 object);   // 0x00000001406E5560

// {V}
{E}& sub_{N}(entt::registry& tRegistry, const entt::entity nEntity, entt::meta_type tType, const JsonObject_1406E5560& tObject)
{
    {E}& tComponent = tRegistry.emplace<{E}>(nEntity);
    sub_00000001406E5560(tComponent, tType, tObject);
    return tComponent;
}
'''
    for a,b in (('{E}',E),('{G}',h(gva)),('{A}',h(assure)),('{S}',h(store)),('{D}',h(desc)),('{V}',h(va)),('{N}','%016X'%va)): t=t.replace(a,b)
    return t
