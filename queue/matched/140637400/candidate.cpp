// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140637400;
struct Type_140637400;
void sub_0000000140620090(Type_140637400& tInstance, Value_140637400* tValue);   // 0x0000000140620090
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140637400*>::resolve() noexcept;   // 0x0000000140629080
template<> Value_140637400* const* entt::meta_any::try_cast<Value_140637400* const>();   // 0x000000014063CEB0
template<> Type_140637400* entt::meta_any::try_cast<Type_140637400>();   // 0x000000014063AAF0

// 0x0000000140637400
template bool entt::internal::setter<Type_140637400, &sub_0000000140620090>(entt::meta_handle, entt::meta_any);
