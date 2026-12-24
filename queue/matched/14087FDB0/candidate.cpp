// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14087FDB0
{
    char _unk0x00[0x1920];
    int tValue;                    // 0x1920
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<int>::resolve() noexcept;   // 0x0000000140875BF0
template<> int const* entt::meta_any::try_cast<int const>();   // 0x0000000140884820
template<> Type_14087FDB0* entt::meta_any::try_cast<Type_14087FDB0>();   // 0x0000000140883DE0

// 0x000000014087FDB0
template bool entt::internal::setter<Type_14087FDB0, &Type_14087FDB0::tValue>(entt::meta_handle, entt::meta_any);
