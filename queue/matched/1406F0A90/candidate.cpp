// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

using Value_1406F0A90 = float;
struct Type_1406F0A90
{
    Value_1406F0A90 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<float>(const operation, const any&, const void*);   // 0x0000000140549040
template<> entt::internal::meta_type_node* entt::internal::meta_node<float>::resolve() noexcept;   // 0x00000001405452E0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406F0A90>::resolve() noexcept;   // 0x00000001406E6ED0
template<> entt::id_type entt::type_seq<Type_1406F0A90>::value() noexcept;   // 0x00000001406F59E0

// 0x00000001406F0A90
template entt::meta_any entt::internal::getter<Type_1406F0A90, &Type_1406F0A90::tValue, entt::as_is_t>(entt::meta_handle);
