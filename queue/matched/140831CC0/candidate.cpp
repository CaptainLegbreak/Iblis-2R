// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_140831CC0
{
    char _unk0x00[0x11C];
    int tValue;                    // 0x11C
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<int>::resolve() noexcept;   // 0x000000014082CB30
template<> int const* entt::meta_any::try_cast<int const>();   // 0x0000000140839550
template<> Type_140831CC0* entt::meta_any::try_cast<Type_140831CC0>();   // 0x0000000140836350

// 0x0000000140831CC0
template bool entt::internal::setter<Type_140831CC0, &Type_140831CC0::tValue>(entt::meta_handle, entt::meta_any);
