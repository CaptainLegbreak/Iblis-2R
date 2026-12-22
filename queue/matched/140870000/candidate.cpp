// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_140870000;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_140870000>::resolve() noexcept;   // 0x0000000140888EB0

// 0x0000000140870000
template auto entt::meta_factory<Type_140870000>::type(const entt::id_type);
