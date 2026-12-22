// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140636B20;
struct Type_140636B20;
Value_140636B20& sub_0000000140620000(Type_140636B20& tInstance);   // 0x0000000140620000
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_140636B20&>(const operation, const any&, const void*);   // 0x000000014063EAA0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140636B20>::resolve() noexcept;   // 0x00000001406293E0
template<> Type_140636B20* entt::meta_any::try_cast<Type_140636B20>();   // 0x000000014063AAF0

// 0x0000000140636B20
template entt::meta_any entt::internal::getter<Type_140636B20, &sub_0000000140620000, entt::as_ref_t>(entt::meta_handle);
