// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

using Value_140680E60 = float;
struct Type_140680E60
{
    Value_140680E60 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<float>(const operation, const any&, const void*);   // 0x00000001404DA7E0
template<> entt::internal::meta_type_node* entt::internal::meta_node<float>::resolve() noexcept;   // 0x00000001404D6A90
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140680E60>::resolve() noexcept;   // 0x00000001406772A0
template<> entt::id_type entt::type_seq<Type_140680E60>::value() noexcept;   // 0x0000000140685DB0

// 0x0000000140680E60
template entt::meta_any entt::internal::getter<Type_140680E60, &Type_140680E60::tValue, entt::as_is_t>(entt::meta_handle);
