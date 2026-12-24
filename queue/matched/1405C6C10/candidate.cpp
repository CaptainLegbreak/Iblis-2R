// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1405C6C10;
struct Type_1405C6C10;
void sub_00000001405B06C0(Type_1405C6C10& tInstance, Value_1405C6C10* tValue);   // 0x00000001405B06C0
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1405C6C10*>::resolve() noexcept;   // 0x00000001405B9B90
template<> Value_1405C6C10* const* entt::meta_any::try_cast<Value_1405C6C10* const>();   // 0x00000001405CD1C0
template<> Type_1405C6C10* entt::meta_any::try_cast<Type_1405C6C10>();   // 0x00000001405CB180

// 0x00000001405C6C10
template bool entt::internal::setter<Type_1405C6C10, &sub_00000001405B06C0>(entt::meta_handle, entt::meta_any);
