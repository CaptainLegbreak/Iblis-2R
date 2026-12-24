// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14081F290
{
    bool tValue;                   // 0x00
};

int sub_0000000140562010();   // 0x0000000140562010
template<> struct entt::type_hash<Type_14081F290>
{
    static entt::id_type value() noexcept { return sub_0000000140562010(); }
};
template<> const void* entt::any::basic_vtable<bool>(const operation, const any&, const void*);   // 0x00000001405CEA80
template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x00000001405BA420
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14081F290>::resolve() noexcept;   // 0x0000000140818E20

// 0x000000014081F290
template entt::meta_any entt::internal::getter<Type_14081F290, &Type_14081F290::tValue, entt::as_is_t>(entt::meta_handle);
