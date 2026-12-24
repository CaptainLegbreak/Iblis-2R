// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406808C0 : int;
struct Type_1406808C0
{
    Value_1406808C0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1406808C0>(const operation, const any&, const void*);   // 0x00000001405589B0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406808C0>::resolve() noexcept;   // 0x000000014050A990
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406808C0>::resolve() noexcept;   // 0x00000001406773B0
template<> entt::id_type entt::type_seq<Type_1406808C0>::value() noexcept;   // 0x0000000140685D50

// 0x00000001406808C0
template entt::meta_any entt::internal::getter<Type_1406808C0, &Type_1406808C0::tValue, entt::as_is_t>(entt::meta_handle);
