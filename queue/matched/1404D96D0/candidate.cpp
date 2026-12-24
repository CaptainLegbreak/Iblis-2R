// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_1404D96D0
{
    Value_1404D96D0(const Value_1404D96D0& other);   // 0x00000001404DA380
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x48];
};
struct Type_1404D96D0
{
    char aUnknown00[0x30];
    Value_1404D96D0 tValue;                   // 0x30
};

template<> const void* entt::any::basic_vtable<Value_1404D96D0>(const operation, const any&, const void*);   // 0x00000001404DA9D0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1404D96D0>::resolve() noexcept;   // 0x00000001404D6870
template<> const Type_1404D96D0* entt::meta_any::try_cast<const Type_1404D96D0>();   // 0x00000001404D9E30

// 0x00000001404D96D0
template entt::meta_any entt::internal::getter<Type_1404D96D0, &Type_1404D96D0::tValue, entt::as_is_t>(entt::meta_handle);
