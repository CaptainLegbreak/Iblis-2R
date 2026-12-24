// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140828FE0
{
    Value_140828FE0(const Value_140828FE0& other);   // 0x00000001400F2880
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0xB8];
};
struct Type_140828FE0
{
    Value_140828FE0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140828FE0>(const operation, const any&, const void*);   // 0x00000001405587B0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140828FE0>::resolve() noexcept;   // 0x000000014050ABB0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140828FE0>::resolve() noexcept;   // 0x0000000140818490
template<> entt::id_type entt::type_seq<Type_140828FE0>::value() noexcept;   // 0x00000001408440C0

// 0x0000000140828FE0
template entt::meta_any entt::internal::getter<Type_140828FE0, &Type_140828FE0::tValue, entt::as_is_t>(entt::meta_handle);
