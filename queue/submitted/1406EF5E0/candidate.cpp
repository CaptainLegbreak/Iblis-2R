// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1406EF5E0;
struct Type_1406EF5E0;
Value_1406EF5E0& sub_0000000140087430(Type_1406EF5E0& tInstance);   // 0x0000000140087430
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_1406EF5E0&>(const operation, const any&, const void*);   // 0x00000001406FD1C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1406EF5E0>::resolve() noexcept;   // 0x00000001406E7EC0
template<> Type_1406EF5E0* entt::meta_any::try_cast<Type_1406EF5E0>();   // 0x00000001406F78B0

// 0x00000001406EF5E0
template entt::meta_any entt::internal::getter<Type_1406EF5E0, &sub_0000000140087430, entt::as_ref_t>(entt::meta_handle);
