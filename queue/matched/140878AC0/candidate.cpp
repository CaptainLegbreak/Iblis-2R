// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_140878AC0 : unsigned long long;
struct Type_140878AC0
{
    char aUnknown00[0x430];
    Value_140878AC0 tValue;                   // 0x430
};

template<> const void* entt::any::basic_vtable<Value_140878AC0>(const operation, const any&, const void*);   // 0x000000014068E4A0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140878AC0>::resolve() noexcept;   // 0x0000000140677F60
template<> const Type_140878AC0* entt::meta_any::try_cast<const Type_140878AC0>();   // 0x0000000140883EC0

// 0x0000000140878AC0
template entt::meta_any entt::internal::getter<Type_140878AC0, &Type_140878AC0::tValue, entt::as_is_t>(entt::meta_handle);
