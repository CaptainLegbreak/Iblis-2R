// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14089A3E0
{
    Value_14089A3E0(const Value_14089A3E0& other);   // 0x0000000140111C30
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0xB8];
};
struct Type_14089A3E0
{
    Value_14089A3E0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14089A3E0>(const operation, const any&, const void*);   // 0x00000001405C7360
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14089A3E0>::resolve() noexcept;   // 0x00000001405795C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14089A3E0>::resolve() noexcept;   // 0x0000000140889830
template<> entt::id_type entt::type_seq<Type_14089A3E0>::value() noexcept;   // 0x00000001408B54C0

// 0x000000014089A3E0
template entt::meta_any entt::internal::getter<Type_14089A3E0, &Type_14089A3E0::tValue, entt::as_is_t>(entt::meta_handle);
