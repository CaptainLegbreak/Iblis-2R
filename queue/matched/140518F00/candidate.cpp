// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

using Value_140518F00 = float;
struct Type_140518F00
{
    Value_140518F00 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<float>(const operation, const any&, const void*);   // 0x00000001404DA7E0
template<> entt::internal::meta_type_node* entt::internal::meta_node<float>::resolve() noexcept;   // 0x00000001404D6A90
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140518F00>::resolve() noexcept;   // 0x000000014050A770
template<> entt::id_type entt::type_seq<Type_140518F00>::value() noexcept;   // 0x00000001404DC850

// 0x0000000140518F00
template entt::meta_any entt::internal::getter<Type_140518F00, &Type_140518F00::tValue, entt::as_is_t>(entt::meta_handle);
