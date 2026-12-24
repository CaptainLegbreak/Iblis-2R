// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1407FEDC0;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1407FEDC0>::resolve() noexcept;   // 0x0000000140817B10

// 0x00000001407FEDC0
template auto entt::meta_factory<Type_1407FEDC0>::type(const entt::id_type);
