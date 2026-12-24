// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1407BE300
{
    char _unk0x00[0xC6];
    bool tValue;                    // 0xC6
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x00000001407BC370
template<> bool const* entt::meta_any::try_cast<bool const>();   // 0x00000001407C80F0
template<> Type_1407BE300* entt::meta_any::try_cast<Type_1407BE300>();   // 0x00000001407C4A40

// 0x00000001407BE300
template bool entt::internal::setter<Type_1407BE300, &Type_1407BE300::tValue>(entt::meta_handle, entt::meta_any);
