// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1408A2120
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};
struct Type_1408A2120
{
    char aUnknown00[0x8];
    Value_1408A2120 tValue;                   // 0x08
};

template<> const void* entt::any::basic_vtable<Value_1408A2120>(const operation, const any&, const void*);   // 0x00000001406FCC60
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408A2120>::resolve() noexcept;   // 0x00000001406E7A80
template<> const Type_1408A2120* entt::meta_any::try_cast<const Type_1408A2120>();   // 0x00000001408BBBF0

// 0x00000001408A2120
template entt::meta_any entt::internal::getter<Type_1408A2120, &Type_1408A2120::tValue, entt::as_is_t>(entt::meta_handle);
