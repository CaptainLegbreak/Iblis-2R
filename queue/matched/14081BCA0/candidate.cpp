// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14081BCA0
{
    float aValue[3];
};
struct Type_14081BCA0
{
    Value_14081BCA0 tValue;             // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14081BCA0>(const operation, const any&, const void*);   // 0x0000000140558490
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14081BCA0>::resolve() noexcept;   // 0x000000014050ADD0
template<> const Type_14081BCA0* entt::meta_any::try_cast<const Type_14081BCA0>();   // 0x0000000140847970

// 0x000000014081BCA0
template entt::meta_any entt::internal::getter<Type_14081BCA0, &Type_14081BCA0::tValue, entt::as_is_t>(entt::meta_handle);
