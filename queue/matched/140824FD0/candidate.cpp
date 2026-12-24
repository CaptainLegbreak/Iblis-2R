// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140824FD0
{
    Value_140824FD0(const Value_140824FD0& other);   // 0x00000001404883D0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x98];
};
struct Type_140824FD0
{
    char aUnknown00[0xB8];
    Value_140824FD0 tValue;                   // 0xB8
};

template<> const void* entt::any::basic_vtable<Value_140824FD0>(const operation, const any&, const void*);   // 0x0000000140853940
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140824FD0>::resolve() noexcept;   // 0x0000000140819250
template<> const Type_140824FD0* entt::meta_any::try_cast<const Type_140824FD0>();   // 0x0000000140848920

// 0x0000000140824FD0
template entt::meta_any entt::internal::getter<Type_140824FD0, &Type_140824FD0::tValue, entt::as_is_t>(entt::meta_handle);
