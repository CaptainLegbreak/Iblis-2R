// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1405BBF20
{
    char _unk0x00[0x44];
    bool tValue;                    // 0x44
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x00000001405BA640
template<> bool const* entt::meta_any::try_cast<bool const>();   // 0x00000001405CD000
template<> Type_1405BBF20* entt::meta_any::try_cast<Type_1405BBF20>();   // 0x00000001405CA1A0

// 0x00000001405BBF20
template bool entt::internal::setter<Type_1405BBF20, &Type_1405BBF20::tValue>(entt::meta_handle, entt::meta_any);
