// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_1407BFAD0;
struct Type_1407BFAD0
{
    Value_1407BFAD0& sub_0000000140078600() const;   // 0x0000000140078600
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code
};

template<> const void* entt::any::basic_vtable<Value_1407BFAD0&>(const operation, const any&, const void*);   // 0x000000014068D590
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1407BFAD0>::resolve() noexcept;   // 0x0000000140678290
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1407BFAD0>::resolve() noexcept;   // 0x00000001407BBC10
template<> entt::id_type entt::type_seq<Type_1407BFAD0>::value() noexcept;   // 0x00000001404CEA80

// 0x00000001407BFAD0
template entt::meta_any entt::internal::getter<Type_1407BFAD0, &Type_1407BFAD0::sub_0000000140078600, entt::as_ref_t>(entt::meta_handle);
