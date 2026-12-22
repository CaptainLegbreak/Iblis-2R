// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405B5540;
struct C1_1405B5540;
struct C2_1405B5540;

struct Visit_1405B5540
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1405B5540& t0, const C1_1405B5540& t1, const C2_1405B5540& t2) const;   // 0x0000000140571FD0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1405B5540 { int aData[24]; };
struct C1_1405B5540 { int aData[52]; };
struct C2_1405B5540 { int aData[4]; };
struct E3_1405B5540 {};
struct X0_1405B5540 { int nUnused; };

// 0x00000001405B5540
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405B5540>, const C0_1405B5540, const C1_1405B5540, const C2_1405B5540, const E3_1405B5540>::traverse<const E3_1405B5540, Visit_1405B5540>(Visit_1405B5540) const;
