// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14057DD70
{
    Value_14057DD70(const Value_14057DD70& other);   // 0x00000001404DA380
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x48];
};
struct Type_14057DD70
{
    Value_14057DD70 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14057DD70>(const operation, const any&, const void*);   // 0x00000001404DA9D0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14057DD70>::resolve() noexcept;   // 0x00000001404D6870
template<> const Type_14057DD70* entt::meta_any::try_cast<const Type_14057DD70>();   // 0x000000014057F040

// 0x000000014057DD70
template entt::meta_any entt::internal::getter<Type_14057DD70, &Type_14057DD70::tValue, entt::as_is_t>(entt::meta_handle);
