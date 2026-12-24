// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14067F200;
struct Type_14067F200
{
    Value_14067F200& sub_0000000140078600() const;   // 0x0000000140078600
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code
};

template<> const void* entt::any::basic_vtable<Value_14067F200&>(const operation, const any&, const void*);   // 0x000000014068D590
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14067F200>::resolve() noexcept;   // 0x0000000140678290
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14067F200>::resolve() noexcept;   // 0x00000001406776E0
template<> entt::id_type entt::type_seq<Type_14067F200>::value() noexcept;   // 0x000000014052B640

// 0x000000014067F200
template entt::meta_any entt::internal::getter<Type_14067F200, &Type_14067F200::sub_0000000140078600, entt::as_ref_t>(entt::meta_handle);
