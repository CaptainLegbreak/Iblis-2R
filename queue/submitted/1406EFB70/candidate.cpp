// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1406EFB70;
struct Type_1406EFB70;
Value_1406EFB70& sub_000000014054B7A0(Type_1406EFB70& tInstance);   // 0x000000014054B7A0
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_1406EFB70&>(const operation, const any&, const void*);   // 0x00000001406FD1C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406EFB70>::resolve() noexcept;   // 0x00000001406E7EC0
template<> Type_1406EFB70* entt::meta_any::try_cast<Type_1406EFB70>();   // 0x00000001406F78B0

// 0x00000001406EFB70
template entt::meta_any entt::internal::getter<Type_1406EFB70, &sub_000000014054B7A0, entt::as_ref_t>(entt::meta_handle);
