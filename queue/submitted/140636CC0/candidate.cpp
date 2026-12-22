// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140636CC0;
struct Type_140636CC0;
void sub_0000000140620020(Type_140636CC0& tInstance, Value_140636CC0* tValue);   // 0x0000000140620020
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140636CC0*>::resolve() noexcept;   // 0x00000001406292C0
template<> Value_140636CC0* const* entt::meta_any::try_cast<Value_140636CC0* const>();   // 0x000000014063CCF0
template<> Type_140636CC0* entt::meta_any::try_cast<Type_140636CC0>();   // 0x000000014063AAF0

// 0x0000000140636CC0
template bool entt::internal::setter<Type_140636CC0, &sub_0000000140620020>(entt::meta_handle, entt::meta_any);
