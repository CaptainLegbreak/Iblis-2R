// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1408F11E0
{
    char _unk0x00[0x1920];
    int tValue;                    // 0x1920
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<int>::resolve() noexcept;   // 0x00000001408E7020
template<> int const* entt::meta_any::try_cast<int const>();   // 0x00000001408F5C50
template<> Type_1408F11E0* entt::meta_any::try_cast<Type_1408F11E0>();   // 0x00000001408F5210

// 0x00000001408F11E0
template bool entt::internal::setter<Type_1408F11E0, &Type_1408F11E0::tValue>(entt::meta_handle, entt::meta_any);
