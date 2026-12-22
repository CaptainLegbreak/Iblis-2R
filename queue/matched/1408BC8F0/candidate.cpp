// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::traverse: visits the entities of one component's pool
// that have every other component, and calls the function with the entity and its components (the empty one is left out).
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408BC8F0 { int aData[52]; };
struct C1_1408BC8F0 { int aData[24]; };
struct C2_1408BC8F0 {};
struct C3_1408BC8F0 { int aData[34]; };

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

typedef void (*Visit_1408BC8F0)(entt::entity, C0_1408BC8F0&, C1_1408BC8F0&, C3_1408BC8F0&);

// 0x00000001408BC8F0
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_1408BC8F0, C1_1408BC8F0, C2_1408BC8F0, C3_1408BC8F0>::traverse<C1_1408BC8F0, Visit_1408BC8F0>(Visit_1408BC8F0) const;
