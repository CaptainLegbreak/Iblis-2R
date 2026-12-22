// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140637060;
struct Type_140637060;
void sub_0000000140620070(Type_140637060& tInstance, Value_140637060* tValue);   // 0x0000000140620070
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140637060*>::resolve() noexcept;   // 0x00000001406291A0
template<> Value_140637060* const* entt::meta_any::try_cast<Value_140637060* const>();   // 0x000000014063CDD0
template<> Type_140637060* entt::meta_any::try_cast<Type_140637060>();   // 0x000000014063AAF0

// 0x0000000140637060
template bool entt::internal::setter<Type_140637060, &sub_0000000140620070>(entt::meta_handle, entt::meta_any);
