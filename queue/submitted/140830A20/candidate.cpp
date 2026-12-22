// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value to text and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_140830C10;
void sub_000000014070C8B0(Type_140830C10& tInstance, const char* szText);   // 0x000000014070C8B0
// iblis: differs the setter as the reflection sees it: the instance's string member, set from text

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140830C10>::resolve() noexcept;   // 0x000000014082CD50
template<> entt::id_type entt::type_seq<Type_140830C10>::value() noexcept;   // 0x000000014053D320
template<> bool entt::meta_any::allow_cast<const char*>();   // 0x00000001406F76D0
template<> const char* const* entt::meta_any::try_cast<const char* const>();   // 0x00000001406FA160

// 0x0000000140830A20
template bool entt::internal::setter<Type_140830C10, &sub_000000014070C8B0>(entt::meta_handle, entt::meta_any);
