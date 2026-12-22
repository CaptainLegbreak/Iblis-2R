// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140636920;
struct Type_140636920;
void sub_0000000140620020(Type_140636920& tInstance, Value_140636920* tValue);   // 0x0000000140620020
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140636920*>::resolve() noexcept;   // 0x00000001406293E0
template<> Value_140636920* const* entt::meta_any::try_cast<Value_140636920* const>();   // 0x000000014063CC10
template<> Type_140636920* entt::meta_any::try_cast<Type_140636920>();   // 0x000000014063AAF0

// 0x0000000140636920
template bool entt::internal::setter<Type_140636920, &sub_0000000140620020>(entt::meta_handle, entt::meta_any);
