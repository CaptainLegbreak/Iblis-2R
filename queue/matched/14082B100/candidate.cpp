// EnTT 3.6 (MIT) internal::getter for a data member reflected with meta_factory::data: the member's value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_14082B100
{
    float aValue[3];
};
struct Type_14082B100
{
    Value_14082B100 tValue;             // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14082B100>(const operation, const any&, const void*);   // 0x0000000140558490
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14082B100>::resolve() noexcept;   // 0x000000014050ADD0
template<> const Type_14082B100* entt::meta_any::try_cast<const Type_14082B100>();   // 0x0000000140849910

// 0x000000014082B100
template entt::meta_any entt::internal::getter<Type_14082B100, &Type_14082B100::tValue, entt::as_is_t>(entt::meta_handle);
