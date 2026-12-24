// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1407C0B80
{
    char _unk0x00[0x11C];
    int tValue;                    // 0x11C
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<int>::resolve() noexcept;   // 0x00000001407BB9F0
template<> int const* entt::meta_any::try_cast<int const>();   // 0x00000001407C8390
template<> Type_1407C0B80* entt::meta_any::try_cast<Type_1407C0B80>();   // 0x00000001407C5190

// 0x00000001407C0B80
template bool entt::internal::setter<Type_1407C0B80, &Type_1407C0B80::tValue>(entt::meta_handle, entt::meta_any);
