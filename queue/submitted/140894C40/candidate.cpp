// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140894C40
{
    Value_140894C40(const Value_140894C40& other);   // 0x00000001404D4AF0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x98];
};
struct Type_140894C40
{
    char aUnknown00[0x228];
    Value_140894C40 tValue;                   // 0x228
};

template<> const void* entt::any::basic_vtable<Value_140894C40>(const operation, const any&, const void*);   // 0x00000001408C4E40
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140894C40>::resolve() noexcept;   // 0x000000014088A5F0
template<> const Type_140894C40* entt::meta_any::try_cast<const Type_140894C40>();   // 0x00000001408B9950

// 0x0000000140894C40
template entt::meta_any entt::internal::getter<Type_140894C40, &Type_140894C40::tValue, entt::as_is_t>(entt::meta_handle);
