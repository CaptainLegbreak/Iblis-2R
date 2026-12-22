// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140636EC0;
struct Type_140636EC0;
Value_140636EC0& sub_0000000140620000(Type_140636EC0& tInstance);   // 0x0000000140620000
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_140636EC0&>(const operation, const any&, const void*);   // 0x000000014063EB90
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140636EC0>::resolve() noexcept;   // 0x00000001406292C0
template<> Type_140636EC0* entt::meta_any::try_cast<Type_140636EC0>();   // 0x000000014063AAF0

// 0x0000000140636EC0
template entt::meta_any entt::internal::getter<Type_140636EC0, &sub_0000000140620000, entt::as_ref_t>(entt::meta_handle);
