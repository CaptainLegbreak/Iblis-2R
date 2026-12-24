// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1406827E0
{
    double value;
};
struct Type_1406827E0
{
    char aUnknown00[0x100];
    Value_1406827E0 tValue;                   // 0x100
};

template<> const void* entt::any::basic_vtable<Value_1406827E0>(const operation, const any&, const void*);   // 0x000000014068DDE0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406827E0>::resolve() noexcept;   // 0x0000000140678070
template<> const Type_1406827E0* entt::meta_any::try_cast<const Type_1406827E0>();   // 0x0000000140688880

// 0x00000001406827E0
template entt::meta_any entt::internal::getter<Type_1406827E0, &Type_1406827E0::tValue, entt::as_is_t>(entt::meta_handle);
