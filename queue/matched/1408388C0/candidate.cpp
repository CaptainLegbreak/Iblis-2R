// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1408388C0
{
    float aValue[3];
};
struct Type_1408388C0
{
    Value_1408388C0 tValue;             // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1408388C0>(const operation, const any&, const void*);   // 0x0000000140558490
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408388C0>::resolve() noexcept;   // 0x000000014050ADD0
template<> const Type_1408388C0* entt::meta_any::try_cast<const Type_1408388C0>();   // 0x000000014084A9A0

// 0x00000001408388C0
template entt::meta_any entt::internal::getter<Type_1408388C0, &Type_1408388C0::tValue, entt::as_is_t>(entt::meta_handle);
