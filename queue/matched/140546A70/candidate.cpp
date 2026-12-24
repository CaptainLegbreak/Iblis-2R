// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140546A70;
struct C1_140546A70;
struct C2_140546A70;

struct Visit_140546A70
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140546A70& t0, const C1_140546A70& t1, const C2_140546A70& t2) const;   // 0x0000000140503660
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140546A70 { int aData[24]; };
struct C1_140546A70 { int aData[52]; };
struct C2_140546A70 { int aData[4]; };
struct E3_140546A70 {};
struct X0_140546A70 { int nUnused; };

// 0x0000000140546A70
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140546A70>, const C0_140546A70, const C1_140546A70, const C2_140546A70, const E3_140546A70>::traverse<const E3_140546A70, Visit_140546A70>(Visit_140546A70) const;
