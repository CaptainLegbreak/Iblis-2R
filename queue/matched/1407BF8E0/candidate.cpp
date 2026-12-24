// EnTT 3.6 (MIT) internal::setter for data set through a function: casts the value to text and passes it on.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1407BFAD0;
void sub_000000014069CBB0(Type_1407BFAD0& tInstance, const char* szText);   // 0x000000014069CBB0
// iblis: differs the setter as the reflection sees it: the instance's string member, set from text

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1407BFAD0>::resolve() noexcept;   // 0x00000001407BBC10
template<> entt::id_type entt::type_seq<Type_1407BFAD0>::value() noexcept;   // 0x00000001404CEA80
template<> bool entt::meta_any::allow_cast<const char*>();   // 0x0000000140687AA0
template<> const char* const* entt::meta_any::try_cast<const char* const>();   // 0x000000014068A530

// 0x00000001407BF8E0
template bool entt::internal::setter<Type_1407BFAD0, &sub_000000014069CBB0>(entt::meta_handle, entt::meta_any);
