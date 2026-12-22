// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1405527D0;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1405527D0>::resolve() noexcept;   // 0x0000000140578C30

// 0x00000001405527D0
template auto entt::meta_factory<Type_1405527D0>::type(const entt::id_type);
