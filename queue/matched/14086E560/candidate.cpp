// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_14086E560;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_14086E560>::resolve() noexcept;   // 0x00000001408890D0

// 0x000000014086E560
template auto entt::meta_factory<Type_14086E560>::type(const entt::id_type);
