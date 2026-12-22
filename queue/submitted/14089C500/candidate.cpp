// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14089C500
{
    float aValue[3];
};
struct Type_14089C500
{
    Value_14089C500 tValue;             // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14089C500>(const operation, const any&, const void*);   // 0x00000001405C7040
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14089C500>::resolve() noexcept;   // 0x00000001405797E0
template<> const Type_14089C500* entt::meta_any::try_cast<const Type_14089C500>();   // 0x00000001408BAE10

// 0x000000014089C500
template entt::meta_any entt::internal::getter<Type_14089C500, &Type_14089C500::tValue, entt::as_is_t>(entt::meta_handle);
