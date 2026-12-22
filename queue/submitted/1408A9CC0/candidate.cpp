// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1408A9CC0
{
    float aValue[3];
};
struct Type_1408A9CC0
{
    Value_1408A9CC0 tValue;             // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1408A9CC0>(const operation, const any&, const void*);   // 0x00000001405C7040
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408A9CC0>::resolve() noexcept;   // 0x00000001405797E0
template<> const Type_1408A9CC0* entt::meta_any::try_cast<const Type_1408A9CC0>();   // 0x00000001408BBEA0

// 0x00000001408A9CC0
template entt::meta_any entt::internal::getter<Type_1408A9CC0, &Type_1408A9CC0::tValue, entt::as_is_t>(entt::meta_handle);
