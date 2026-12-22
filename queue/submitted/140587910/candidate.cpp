// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

using Value_140587910 = float;
struct Type_140587910
{
    Value_140587910 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<float>(const operation, const any&, const void*);   // 0x0000000140549040
template<> entt::internal::meta_type_node* entt::internal::meta_node<float>::resolve() noexcept;   // 0x00000001405452E0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140587910>::resolve() noexcept;   // 0x0000000140579180
template<> entt::id_type entt::type_seq<Type_140587910>::value() noexcept;   // 0x000000014054B0B0

// 0x0000000140587910
template entt::meta_any entt::internal::getter<Type_140587910, &Type_140587910::tValue, entt::as_is_t>(entt::meta_handle);
