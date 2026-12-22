// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1408F2930
{
    float fX;
    float fY;
};
struct Type_1408F2930
{
    Value_1408F2930 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1408F2930>(const operation, const any&, const void*);   // 0x00000001406FDA10
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408F2930>::resolve() noexcept;   // 0x00000001406E7CA0
template<> const Type_1408F2930* entt::meta_any::try_cast<const Type_1408F2930>();   // 0x00000001408F5770

// 0x00000001408F2930
template entt::meta_any entt::internal::getter<Type_1408F2930, &Type_1408F2930::tValue, entt::as_is_t>(entt::meta_handle);
