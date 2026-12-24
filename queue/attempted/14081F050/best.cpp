// EnTT 3.6 (MIT) internal::setter for a one-byte enum data member: casts the value and stores it in the instance.
// iblis: std:c++17
#include "entt/entt.hpp"

enum class Result_1407FA670 : unsigned char;
struct Type_14081F050
{
    Result_1407FA670 tValue;                   // 0x00
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14081F050>::resolve() noexcept;   // 0x0000000140818E20
// iblis: differs the linker folded this resolve with the enum's, which has the same code
template<> entt::id_type entt::type_seq<Type_14081F050>::value() noexcept;   // 0x0000000140562010
template<> bool entt::meta_any::allow_cast<Result_1407FA670>();   // 0x00000001405CA540
template<> const Result_1407FA670* entt::meta_any::try_cast<const Result_1407FA670>();   // 0x00000001405CD0E0

// 0x000000014081F050
template bool entt::internal::setter<Type_14081F050, &Type_14081F050::tValue>(entt::meta_handle, entt::meta_any);
