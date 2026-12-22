// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_1405ECAA0
{
    Value_1405ECAA0(const Value_1405ECAA0& other);   // 0x0000000140548BD0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x48];
};
struct Type_1405ECAA0
{
    Value_1405ECAA0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_1405ECAA0>(const operation, const any&, const void*);   // 0x0000000140549230
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1405ECAA0>::resolve() noexcept;   // 0x00000001405450C0
template<> const Type_1405ECAA0* entt::meta_any::try_cast<const Type_1405ECAA0>();   // 0x00000001405EDDA0

// 0x00000001405ECAA0
template entt::meta_any entt::internal::getter<Type_1405ECAA0, &Type_1405ECAA0::tValue, entt::as_is_t>(entt::meta_handle);
