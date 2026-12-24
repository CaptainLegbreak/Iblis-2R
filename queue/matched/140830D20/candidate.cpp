// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140830D20
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};
struct Type_140830D20
{
    char aUnknown00[0x8];
    Value_140830D20 tValue;                   // 0x08
};

template<> const void* entt::any::basic_vtable<Value_140830D20>(const operation, const any&, const void*);   // 0x000000014068D030
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140830D20>::resolve() noexcept;   // 0x0000000140677E50
template<> const Type_140830D20* entt::meta_any::try_cast<const Type_140830D20>();   // 0x000000014084A6F0

// 0x0000000140830D20
template entt::meta_any entt::internal::getter<Type_140830D20, &Type_140830D20::tValue, entt::as_is_t>(entt::meta_handle);
