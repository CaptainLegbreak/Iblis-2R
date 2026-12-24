// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14087A860
{
    Value_14087A860(const Value_14087A860& other);   // 0x000000014007E1A0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x30];
};
struct Type_14087A860
{
    char aUnknown00[0x17F8];
    Value_14087A860 tValue;                   // 0x17F8
};

template<> const void* entt::any::basic_vtable<Value_14087A860>(const operation, const any&, const void*);   // 0x00000001408849C0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14087A860>::resolve() noexcept;   // 0x0000000140875D00
template<> const Type_14087A860* entt::meta_any::try_cast<const Type_14087A860>();   // 0x0000000140883EC0

// 0x000000014087A860
template entt::meta_any entt::internal::getter<Type_14087A860, &Type_14087A860::tValue, entt::as_is_t>(entt::meta_handle);
