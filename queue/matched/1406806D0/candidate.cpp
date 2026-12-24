// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Value_1406808C0 : int;
struct Type_1406808C0
{
    Value_1406808C0 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1406808C0>::resolve() noexcept;   // 0x00000001406773B0
template<> entt::id_type entt::type_seq<Type_1406808C0>::value() noexcept;   // 0x0000000140685D50
template<> bool entt::meta_any::allow_cast<Value_1406808C0>();   // 0x0000000140535F40
template<> const Value_1406808C0* entt::meta_any::try_cast<const Value_1406808C0>();   // 0x000000014054EA20

// 0x00000001406806D0
template bool entt::internal::setter<Type_1406808C0, &Type_1406808C0::tValue>(entt::meta_handle, entt::meta_any);
