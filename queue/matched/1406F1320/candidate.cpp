// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1406F1320
{
    double value;
};
struct Type_1406F1320
{
    char aUnknown00[0x70];
    Value_1406F1320 tValue;                   // 0x70
};

template<> const void* entt::any::basic_vtable<Value_1406F1320>(const operation, const any&, const void*);   // 0x00000001406FDA10
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406F1320>::resolve() noexcept;   // 0x00000001406E7CA0
template<> const Type_1406F1320* entt::meta_any::try_cast<const Type_1406F1320>();   // 0x00000001406F81F0

// 0x00000001406F1320
template entt::meta_any entt::internal::getter<Type_1406F1320, &Type_1406F1320::tValue, entt::as_is_t>(entt::meta_handle);
