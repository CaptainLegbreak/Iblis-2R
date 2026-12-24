// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1405C71B0;
struct Type_1405C71B0;
Value_1405C71B0& sub_00000001405B06B0(Type_1405C71B0& tInstance);   // 0x00000001405B06B0
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_1405C71B0&>(const operation, const any&, const void*);   // 0x00000001405CF130
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1405C71B0>::resolve() noexcept;   // 0x00000001405B9A70
template<> Type_1405C71B0* entt::meta_any::try_cast<Type_1405C71B0>();   // 0x00000001405CB180

// 0x00000001405C71B0
template entt::meta_any entt::internal::getter<Type_1405C71B0, &sub_00000001405B06B0, entt::as_ref_t>(entt::meta_handle);
