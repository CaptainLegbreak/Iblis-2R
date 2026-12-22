// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1409641B0 { int aData[52]; };
struct C1_1409641B0 { int aData[19]; };
struct E2_1409641B0 {};

void sub_000000014095EB50(void* p0, C0_1409641B0& t0, const C1_1409641B0& t1, void* p3, void* p4, void* p5, bool b6, bool b7);   // 0x000000014095EB50

struct Visit_1409641B0
{
    void* p0;                           // 0x00
    void* p1;                           // 0x08
    void* p2;                           // 0x10
    void* p3;                           // 0x18

    void operator()(entt::entity, C0_1409641B0& t0, const C1_1409641B0& t1) const
    {
        sub_000000014095EB50(p0, t0, t1, p1, p2, p3, false, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1409641B0 { int nUnused; };

// 0x00000001409641B0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1409641B0>, C0_1409641B0, const C1_1409641B0, const E2_1409641B0>::traverse<C0_1409641B0, Visit_1409641B0>(Visit_1409641B0) const;
