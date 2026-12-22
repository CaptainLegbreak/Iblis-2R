// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406F04F0 : int;
struct Type_1406F04F0
{
    Value_1406F04F0 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406F04F0>::resolve() noexcept;   // 0x00000001406E6FE0
template<> entt::id_type entt::type_seq<Type_1406F04F0>::value() noexcept;   // 0x00000001406F5980
template<> bool entt::meta_any::allow_cast<Value_1406F04F0>();   // 0x00000001405A4870
template<> const Value_1406F04F0* entt::meta_any::try_cast<const Value_1406F04F0>();   // 0x00000001405BD4F0

// 0x00000001406F0300
template bool entt::internal::setter<Type_1406F04F0, &Type_1406F04F0::tValue>(entt::meta_handle, entt::meta_any);
