// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1405C76F0;
struct Type_1405C76F0;
void sub_00000001405B0720(Type_1405C76F0& tInstance, Value_1405C76F0* tValue);   // 0x00000001405B0720
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1405C76F0*>::resolve() noexcept;   // 0x00000001405B9830
template<> Value_1405C76F0* const* entt::meta_any::try_cast<Value_1405C76F0* const>();   // 0x00000001405CD460
template<> Type_1405C76F0* entt::meta_any::try_cast<Type_1405C76F0>();   // 0x00000001405CB180

// 0x00000001405C76F0
template bool entt::internal::setter<Type_1405C76F0, &sub_00000001405B0720>(entt::meta_handle, entt::meta_any);
