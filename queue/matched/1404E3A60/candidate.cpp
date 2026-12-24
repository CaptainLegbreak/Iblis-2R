// EnTT 3.6 (MIT) meta_factory<Type>::type: puts the type's node in the global list under an id.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Type_1404E3A60;

template<> entt::internal::meta_type_node* entt::internal::meta_node<Type_1404E3A60>::resolve() noexcept;   // 0x000000014050A330

// 0x00000001404E3A60
template auto entt::meta_factory<Type_1404E3A60>::type(const entt::id_type);
