// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_1408EBC90
{
    Value_1408EBC90(const Value_1408EBC90& other);   // 0x000000014008D810
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x30];
};
struct Type_1408EBC90
{
    char aUnknown00[0x17F8];
    Value_1408EBC90 tValue;                   // 0x17F8
};

template<> const void* entt::any::basic_vtable<Value_1408EBC90>(const operation, const any&, const void*);   // 0x00000001408F5DF0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408EBC90>::resolve() noexcept;   // 0x00000001408E7130
template<> const Type_1408EBC90* entt::meta_any::try_cast<const Type_1408EBC90>();   // 0x00000001408F52F0

// 0x00000001408EBC90
template entt::meta_any entt::internal::getter<Type_1408EBC90, &Type_1408EBC90::tValue, entt::as_is_t>(entt::meta_handle);
