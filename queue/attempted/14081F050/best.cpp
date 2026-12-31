// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_14081F050 : unsigned char;
struct Type_14081F050
{
    Value_14081F050 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14081F050>::resolve() noexcept;   // 0x0000000140818E20
// The hash is the type's sequence number; this call of it stays a call.
entt::id_type sub_0000000140562010();   // 0x0000000140562010
template<> struct entt::type_hash<Type_14081F050> { static id_type value() { return sub_0000000140562010(); } };
template<> bool entt::meta_any::allow_cast<Value_14081F050>();   // 0x00000001405CA540
template<> const Value_14081F050* entt::meta_any::try_cast<const Value_14081F050>();   // 0x00000001405CD0E0

// 0x000000014081F050
template bool entt::internal::setter<Type_14081F050, &Type_14081F050::tValue>(entt::meta_handle, entt::meta_any);
