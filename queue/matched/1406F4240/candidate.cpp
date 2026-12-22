// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406F4240 : int;
struct Type_1406F4240
{
    Value_1406F4240 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1406F4240>(const operation, const any&, const void*);   // 0x000000014063E210
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406F4240>::resolve() noexcept;   // 0x000000014062A0C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406F4240>::resolve() noexcept;   // 0x00000001406E6650
template<> entt::id_type entt::type_seq<Type_1406F4240>::value() noexcept;   // 0x000000014059A310

// 0x00000001406F4240
template entt::meta_any entt::internal::getter<Type_1406F4240, &Type_1406F4240::tValue, entt::as_is_t>(entt::meta_handle);
