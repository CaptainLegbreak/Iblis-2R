// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406F4240 : int;
struct Type_1406F4240
{
    Value_1406F4240 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406F4240>::resolve() noexcept;   // 0x00000001406E6650
template<> entt::id_type entt::type_seq<Type_1406F4240>::value() noexcept;   // 0x000000014059A310
template<> bool entt::meta_any::allow_cast<Value_1406F4240>();   // 0x0000000140639BF0
template<> const Value_1406F4240* entt::meta_any::try_cast<const Value_1406F4240>();   // 0x000000014063C890

// 0x00000001406F4050
template bool entt::internal::setter<Type_1406F4240, &Type_1406F4240::tValue>(entt::meta_handle, entt::meta_any);
