// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140637260;
struct Type_140637260;
Value_140637260& sub_0000000140620000(Type_140637260& tInstance);   // 0x0000000140620000
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_140637260&>(const operation, const any&, const void*);   // 0x000000014063EC80
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140637260>::resolve() noexcept;   // 0x00000001406291A0
template<> Type_140637260* entt::meta_any::try_cast<Type_140637260>();   // 0x000000014063AAF0

// 0x0000000140637260
template entt::meta_any entt::internal::getter<Type_140637260, &sub_0000000140620000, entt::as_ref_t>(entt::meta_handle);
