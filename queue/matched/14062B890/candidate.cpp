// EnTT 3.6 (MIT) internal::setter for a data member: casts the value and stores it.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14062B890
{
    char _unk0x00[0x44];
    bool tValue;                    // 0x44
};

template<> entt::internal::meta_type_node* entt::internal::meta_node<bool>::resolve() noexcept;   // 0x0000000140629FB0
template<> bool const* entt::meta_any::try_cast<bool const>();   // 0x000000014063C970
template<> Type_14062B890* entt::meta_any::try_cast<Type_14062B890>();   // 0x0000000140639B10

// 0x000000014062B890
template bool entt::internal::setter<Type_14062B890, &Type_14062B890::tValue>(entt::meta_handle, entt::meta_any);
