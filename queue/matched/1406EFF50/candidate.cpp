// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406EFF50 : int;
struct Type_1406EFF50
{
    Value_1406EFF50 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1406EFF50>(const operation, const any&, const void*);   // 0x000000014063E210
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406EFF50>::resolve() noexcept;   // 0x000000014062A0C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406EFF50>::resolve() noexcept;   // 0x00000001406E70F0
template<> entt::id_type entt::type_seq<Type_1406EFF50>::value() noexcept;   // 0x00000001406F5920

// 0x00000001406EFF50
template entt::meta_any entt::internal::getter<Type_1406EFF50, &Type_1406EFF50::tValue, entt::as_is_t>(entt::meta_handle);
