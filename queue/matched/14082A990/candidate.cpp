// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14082A990
{
    Value_14082A990(const Value_14082A990& other);   // 0x00000001401F2B60
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x58];
};
struct Type_14082A990
{
    Value_14082A990 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14082A990>(const operation, const any&, const void*);   // 0x0000000140558290
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14082A990>::resolve() noexcept;   // 0x000000014050AEE0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14082A990>::resolve() noexcept;   // 0x0000000140818270
template<> entt::id_type entt::type_seq<Type_14082A990>::value() noexcept;   // 0x000000014054BC40

// 0x000000014082A990
template entt::meta_any entt::internal::getter<Type_14082A990, &Type_14082A990::tValue, entt::as_is_t>(entt::meta_handle);
