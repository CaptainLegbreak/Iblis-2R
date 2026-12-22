// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1406F2410
{
    double value;
};
struct Type_1406F2410
{
    char aUnknown00[0x100];
    Value_1406F2410 tValue;                   // 0x100
};

template<> const void* entt::any::basic_vtable<Value_1406F2410>(const operation, const any&, const void*);   // 0x00000001406FDA10
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406F2410>::resolve() noexcept;   // 0x00000001406E7CA0
template<> const Type_1406F2410* entt::meta_any::try_cast<const Type_1406F2410>();   // 0x00000001406F84B0

// 0x00000001406F2410
template entt::meta_any entt::internal::getter<Type_1406F2410, &Type_1406F2410::tValue, entt::as_is_t>(entt::meta_handle);
