// EnTT 3.6 (MIT) internal::getter for a data member too big for the any: a copy on the heap, in a meta_any.
// iblis: std:c++17
#include "D2R/Allocator.h"
#include "entt/entt.hpp"

struct Value_14060A4D0
{
    Value_14060A4D0(const Value_14060A4D0& other);   // 0x000000014060B620
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
    static void* operator new(size_t, void* pPlace) noexcept { return pPlace; }

    char aData[0x18];
};
struct Type_14060A4D0
{
    Value_14060A4D0 tValue;                   // 0x00
};

template<> const void* entt::any::basic_vtable<Value_14060A4D0>(const operation, const any&, const void*);   // 0x000000014060BE00
template<> entt::internal::meta_type_node* entt::internal::meta_node<Value_14060A4D0>::resolve() noexcept;   // 0x0000000140609BC0
template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14060A4D0>::resolve() noexcept;   // 0x0000000140609CD0
template<> entt::id_type entt::type_seq<Type_14060A4D0>::value() noexcept;   // 0x00000001405BA5F0

// 0x000000014060A4D0
template entt::meta_any entt::internal::getter<Type_14060A4D0, &Type_14060A4D0::tValue, entt::as_is_t>(entt::meta_handle);
