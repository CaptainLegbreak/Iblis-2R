// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_140890690
{
    bool tValue;                   // 0x00
};

int sub_00000001405D0BC0();   // 0x00000001405D0BC0
template<> struct entt::type_hash<Type_140890690>
{
    static entt::id_type value() noexcept { return sub_00000001405D0BC0(); }
};
template<> const void* entt::any::basic_vtable<bool>(const operation, const any&, const void*);   // 0x000000014063E3F0
template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x0000000140629D90
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140890690>::resolve() noexcept;   // 0x000000014088A1C0

// 0x0000000140890690
template entt::meta_any entt::internal::getter<Type_140890690, &Type_140890690::tValue, entt::as_is_t>(entt::meta_handle);
