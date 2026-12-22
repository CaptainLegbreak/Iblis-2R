// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_14082F640 : unsigned char;
struct Type_14082F640
{
    char aUnknown00[0xC6];
    Value_14082F640 tValue;                   // 0xC6
};

template<> const void* entt::any::basic_vtable<Value_14082F640>(const operation, const any&, const void*);   // 0x000000014083A420
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14082F640>::resolve() noexcept;   // 0x000000014082D4B0
template<> const Type_14082F640* entt::meta_any::try_cast<const Type_14082F640>();   // 0x0000000140835CE0

// 0x000000014082F640
template entt::meta_any entt::internal::getter<Type_14082F640, &Type_14082F640::tValue, entt::as_is_t>(entt::meta_handle);
