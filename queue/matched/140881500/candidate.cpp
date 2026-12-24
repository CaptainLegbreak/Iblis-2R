// EnTT 3.6 (MIT) internal::getter for a data member: its value in a meta_any.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Value_140881500
{
    float fX;
    float fY;
};
struct Type_140881500
{
    Value_140881500 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140881500>(const operation, const any&, const void*);   // 0x000000014068DDE0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140881500>::resolve() noexcept;   // 0x0000000140678070
template<> const Type_140881500* entt::meta_any::try_cast<const Type_140881500>();   // 0x0000000140884340

// 0x0000000140881500
template entt::meta_any entt::internal::getter<Type_140881500, &Type_140881500::tValue, entt::as_is_t>(entt::meta_handle);
