// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14082F440
{
    char _unk0x00[0xC6];
    bool tValue;                    // 0xC6
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x000000014082D4B0
template<> bool const* entt::meta_any::try_cast<bool const>();   // 0x00000001408392B0
template<> Type_14082F440* entt::meta_any::try_cast<Type_14082F440>();   // 0x0000000140835C00

// 0x000000014082F440
template bool entt::internal::setter<Type_14082F440, &Type_14082F440::tValue>(entt::meta_handle, entt::meta_any);
