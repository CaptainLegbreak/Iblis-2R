// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14067F9B0;
struct Type_14067F9B0;
Value_14067F9B0& sub_0000000140078600(Type_14067F9B0& tInstance);   // 0x0000000140078600
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_14067F9B0&>(const operation, const any&, const void*);   // 0x000000014068D590
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14067F9B0>::resolve() noexcept;   // 0x0000000140678290
template<> Type_14067F9B0* entt::meta_any::try_cast<Type_14067F9B0>();   // 0x0000000140687C80

// 0x000000014067F9B0
template entt::meta_any entt::internal::getter<Type_14067F9B0, &sub_0000000140078600, entt::as_ref_t>(entt::meta_handle);
