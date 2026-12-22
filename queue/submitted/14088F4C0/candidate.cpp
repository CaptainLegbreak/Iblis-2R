// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14088F4C0
{
    Value_14088F4C0(const Value_14088F4C0& other);   // 0x0000000140237810
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x58];
};
struct Type_14088F4C0
{
    Value_14088F4C0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14088F4C0>(const operation, const any&, const void*);   // 0x00000001405C6E40
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14088F4C0>::resolve() noexcept;   // 0x00000001405798F0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14088F4C0>::resolve() noexcept;   // 0x000000014088A3D0
template<> entt::id_type entt::type_seq<Type_14088F4C0>::value() noexcept;   // 0x00000001405BA4D0

// 0x000000014088F4C0
template entt::meta_any entt::internal::getter<Type_14088F4C0, &Type_14088F4C0::tValue, entt::as_is_t>(entt::meta_handle);
