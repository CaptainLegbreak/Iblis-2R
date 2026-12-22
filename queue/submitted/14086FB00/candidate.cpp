// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14086FB00;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14086FB00>::resolve() noexcept;   // 0x0000000140888FC0

// 0x000000014086FB00
template auto entt::meta_factory<Type_14086FB00>::type(const entt::id_type);
