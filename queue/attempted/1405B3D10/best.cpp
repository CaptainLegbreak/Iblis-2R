// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::traverse: visits the entities of one component's pool that
// have every other component, and calls the functor with their components. This one goes through an empty component.
#include <intrin.h>
#include <cstdint>
#include <tuple>

struct C0_1405B3D10;
struct C1_1405B3D10;
struct C2_1405B3D10;
struct E3_1405B3D10;
struct Visit_1405B3D10;

// The visit itself. It never reads its second and fourth parameters, so the original sets nothing for them.
void sub_000000014056E6D0(const Visit_1405B3D10& tVisit, std::uint32_t nUnused, C0_1405B3D10& t0, C1_1405B3D10& tUnused, C2_1405B3D10& t2);   // 0x000000014056E6D0

struct Visit_1405B3D10
{
    void* aCaptures[1];

    void operator()(C0_1405B3D10& t0, C1_1405B3D10& t1, C2_1405B3D10& t2) const
    {
        sub_000000014056E6D0(*this, 0, t0, t1, t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1405B3D10 { int aData[4]; };
struct C1_1405B3D10 { int aData[12]; };
struct C2_1405B3D10 { int aData[3]; };
struct E3_1405B3D10 {};

// 0x00000001405B3D10
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_1405B3D10, C1_1405B3D10, C2_1405B3D10, E3_1405B3D10>::traverse<E3_1405B3D10, Visit_1405B3D10>(Visit_1405B3D10) const;
