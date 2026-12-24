// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_140684610 : int;
struct Type_140684610
{
    Value_140684610 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140684610>::resolve() noexcept;   // 0x0000000140676A20
template<> entt::id_type entt::type_seq<Type_140684610>::value() noexcept;   // 0x000000014052B9E0
template<> bool entt::meta_any::allow_cast<Value_140684610>();   // 0x00000001405CA280
template<> const Value_140684610* entt::meta_any::try_cast<const Value_140684610>();   // 0x00000001405CCF20

// 0x0000000140684420
template bool entt::internal::setter<Type_140684610, &Type_140684610::tValue>(entt::meta_handle, entt::meta_any);
