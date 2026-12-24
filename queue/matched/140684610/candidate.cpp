// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_140684610 : int;
struct Type_140684610
{
    Value_140684610 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140684610>(const operation, const any&, const void*);   // 0x00000001405CE8A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140684610>::resolve() noexcept;   // 0x00000001405BA750
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140684610>::resolve() noexcept;   // 0x0000000140676A20
template<> entt::id_type entt::type_seq<Type_140684610>::value() noexcept;   // 0x000000014052B9E0

// 0x0000000140684610
template entt::meta_any entt::internal::getter<Type_140684610, &Type_140684610::tValue, entt::as_is_t>(entt::meta_handle);
