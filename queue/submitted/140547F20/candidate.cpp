// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_140547F20
{
    Value_140547F20(const Value_140547F20& other);   // 0x0000000140548BD0
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x48];
};
struct Type_140547F20
{
    char aUnknown00[0x30];
    Value_140547F20 tValue;                   // 0x30
};

template<> const void* entt::any::basic_vtable<Value_140547F20>(const operation, const any&, const void*);   // 0x0000000140549230
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_140547F20>::resolve() noexcept;   // 0x00000001405450C0
template<> const Type_140547F20* entt::meta_any::try_cast<const Type_140547F20>();   // 0x0000000140548680

// 0x0000000140547F20
template entt::meta_any entt::internal::getter<Type_140547F20, &Type_140547F20::tValue, entt::as_is_t>(entt::meta_handle);
