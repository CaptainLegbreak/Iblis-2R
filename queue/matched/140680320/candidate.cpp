// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_140680320 : int;
struct Type_140680320
{
    Value_140680320 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140680320>(const operation, const any&, const void*);   // 0x00000001405CE8A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140680320>::resolve() noexcept;   // 0x00000001405BA750
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140680320>::resolve() noexcept;   // 0x00000001406774C0
template<> entt::id_type entt::type_seq<Type_140680320>::value() noexcept;   // 0x0000000140685CF0

// 0x0000000140680320
template entt::meta_any entt::internal::getter<Type_140680320, &Type_140680320::tValue, entt::as_is_t>(entt::meta_handle);
