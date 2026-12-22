// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140582150
{
    Value_140582150(const Value_140582150& other);   // 0x0000000140111C30
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0xB8];
};
struct Type_140582150
{
    Value_140582150 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140582150>(const operation, const any&, const void*);   // 0x00000001405C7360
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140582150>::resolve() noexcept;   // 0x00000001405795C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140582150>::resolve() noexcept;   // 0x00000001405796D0
template<> entt::id_type entt::type_seq<Type_140582150>::value() noexcept;   // 0x000000014059B3D0

// 0x0000000140582150
template entt::meta_any entt::internal::getter<Type_140582150, &Type_140582150::tValue, entt::as_is_t>(entt::meta_handle);
