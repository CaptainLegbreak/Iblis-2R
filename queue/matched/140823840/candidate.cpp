// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140823840
{
    Value_140823840(const Value_140823840& other);   // 0x00000001404883D0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x98];
};
struct Type_140823840
{
    char aUnknown00[0x228];
    Value_140823840 tValue;                   // 0x228
};

template<> const void* entt::any::basic_vtable<Value_140823840>(const operation, const any&, const void*);   // 0x0000000140853940
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140823840>::resolve() noexcept;   // 0x0000000140819250
template<> const Type_140823840* entt::meta_any::try_cast<const Type_140823840>();   // 0x0000000140848450

// 0x0000000140823840
template entt::meta_any entt::internal::getter<Type_140823840, &Type_140823840::tValue, entt::as_is_t>(entt::meta_handle);
