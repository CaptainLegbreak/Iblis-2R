// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_1408963D0
{
    Value_1408963D0(const Value_1408963D0& other);   // 0x00000001404D4AF0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x98];
};
struct Type_1408963D0
{
    char aUnknown00[0xB8];
    Value_1408963D0 tValue;                   // 0xB8
};

template<> const void* entt::any::basic_vtable<Value_1408963D0>(const operation, const any&, const void*);   // 0x00000001408C4E40
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_1408963D0>::resolve() noexcept;   // 0x000000014088A5F0
template<> const Type_1408963D0* entt::meta_any::try_cast<const Type_1408963D0>();   // 0x00000001408B9E20

// 0x00000001408963D0
template entt::meta_any entt::internal::getter<Type_1408963D0, &Type_1408963D0::tValue, entt::as_is_t>(entt::meta_handle);
