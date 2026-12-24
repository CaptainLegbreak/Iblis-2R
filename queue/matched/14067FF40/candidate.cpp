// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14067FF40;
struct Type_14067FF40;
Value_14067FF40& sub_00000001404DCF40(Type_14067FF40& tInstance);   // 0x00000001404DCF40
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code

template<> const void* entt::any::basic_vtable<Value_14067FF40&>(const operation, const any&, const void*);   // 0x000000014068D590
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14067FF40>::resolve() noexcept;   // 0x0000000140678290
template<> Type_14067FF40* entt::meta_any::try_cast<Type_14067FF40>();   // 0x0000000140687C80

// 0x000000014067FF40
template entt::meta_any entt::internal::getter<Type_14067FF40, &sub_00000001404DCF40, entt::as_ref_t>(entt::meta_handle);
