// EnTT 3.6 (MIT) internal::getter for an accessor: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140830C10;
struct Type_140830C10
{
    Value_140830C10& sub_0000000140087430() const;   // 0x0000000140087430
// iblis: differs the accessor as the reflection sees it; the linker folds accessors with the same code
};

template<> const void* entt::any::basic_vtable<Value_140830C10&>(const operation, const any&, const void*);   // 0x00000001406FD1C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140830C10>::resolve() noexcept;   // 0x00000001406E7EC0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140830C10>::resolve() noexcept;   // 0x000000014082CD50
template<> entt::id_type entt::type_seq<Type_140830C10>::value() noexcept;   // 0x000000014053D320

// 0x0000000140830C10
template entt::meta_any entt::internal::getter<Type_140830C10, &Type_140830C10::sub_0000000140087430, entt::as_ref_t>(entt::meta_handle);
