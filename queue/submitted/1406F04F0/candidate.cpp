// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406F04F0 : int;
struct Type_1406F04F0
{
    Value_1406F04F0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1406F04F0>(const operation, const any&, const void*);   // 0x00000001405C7560
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406F04F0>::resolve() noexcept;   // 0x00000001405793A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406F04F0>::resolve() noexcept;   // 0x00000001406E6FE0
template<> entt::id_type entt::type_seq<Type_1406F04F0>::value() noexcept;   // 0x00000001406F5980

// 0x00000001406F04F0
template entt::meta_any entt::internal::getter<Type_1406F04F0, &Type_1406F04F0::tValue, entt::as_is_t>(entt::meta_handle);
