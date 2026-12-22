// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140636580;
struct Type_140636580;
void sub_0000000140620010(Type_140636580& tInstance, Value_140636580* tValue);   // 0x0000000140620010
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140636580*>::resolve() noexcept;   // 0x0000000140629500
template<> Value_140636580* const* entt::meta_any::try_cast<Value_140636580* const>();   // 0x000000014063CB30
template<> Type_140636580* entt::meta_any::try_cast<Type_140636580>();   // 0x000000014063AAF0

// 0x0000000140636580
template bool entt::internal::setter<Type_140636580, &sub_0000000140620010>(entt::meta_handle, entt::meta_any);
