// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_14067ECB0 : int;
struct Type_14067ECB0
{
    Value_14067ECB0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14067ECB0>(const operation, const any&, const void*);   // 0x000000014068D3C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14067ECB0>::resolve() noexcept;   // 0x00000001406777F0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14067ECB0>::resolve() noexcept;   // 0x0000000140677900
template<> entt::id_type entt::type_seq<Type_14067ECB0>::value() noexcept;   // 0x000000014052B6D0

// 0x000000014067ECB0
template entt::meta_any entt::internal::getter<Type_14067ECB0, &Type_14067ECB0::tValue, entt::as_is_t>(entt::meta_handle);
