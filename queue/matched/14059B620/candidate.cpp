// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14059B620
{
    Value_14059B620(const Value_14059B620& other);   // 0x000000014059C770
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x18];
};
struct Type_14059B620
{
    Value_14059B620 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14059B620>(const operation, const any&, const void*);   // 0x000000014059CEC0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14059B620>::resolve() noexcept;   // 0x000000014059AD10
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14059B620>::resolve() noexcept;   // 0x000000014059AE20
template<> entt::id_type entt::type_seq<Type_14059B620>::value() noexcept;   // 0x000000014054BB20

// 0x000000014059B620
template entt::meta_any entt::internal::getter<Type_14059B620, &Type_14059B620::tValue, entt::as_is_t>(entt::meta_handle);
