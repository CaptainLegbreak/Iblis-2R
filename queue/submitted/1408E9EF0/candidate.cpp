// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1408E9EF0 : unsigned long long;
struct Type_1408E9EF0
{
    char aUnknown00[0x430];
    Value_1408E9EF0 tValue;                   // 0x430
};

template<> const void* entt::any::basic_vtable<Value_1408E9EF0>(const operation, const any&, const void*);   // 0x00000001406FE0D0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408E9EF0>::resolve() noexcept;   // 0x00000001406E7B90
template<> const Type_1408E9EF0* entt::meta_any::try_cast<const Type_1408E9EF0>();   // 0x00000001408F52F0

// 0x00000001408E9EF0
template entt::meta_any entt::internal::getter<Type_1408E9EF0, &Type_1408E9EF0::tValue, entt::as_is_t>(entt::meta_handle);
