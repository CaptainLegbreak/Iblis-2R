// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_140552310;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140552310>::resolve() noexcept;   // 0x0000000140578D40

// 0x0000000140552310
template auto entt::meta_factory<Type_140552310>::type(const entt::id_type);
