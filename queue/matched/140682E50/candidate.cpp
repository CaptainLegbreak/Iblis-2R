// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140682E50
{
    Value_140682E50(const Value_140682E50& other);   // 0x00000001404DA380
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x48];
};
struct Type_140682E50
{
    Value_140682E50 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_140682E50>(const operation, const any&, const void*);   // 0x00000001404DA9D0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140682E50>::resolve() noexcept;   // 0x00000001404D6870
template<> const Type_140682E50* entt::meta_any::try_cast<const Type_140682E50>();   // 0x0000000140688A40

// 0x0000000140682E50
template entt::meta_any entt::internal::getter<Type_140682E50, &Type_140682E50::tValue, entt::as_is_t>(entt::meta_handle);
