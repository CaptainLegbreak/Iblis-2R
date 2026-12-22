// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with their components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

struct C0_1405B12D0;
struct C1_1405B12D0;
struct C2_1405B12D0;
struct C3_1405B12D0;
struct Visit_1405B12D0;

// The visit itself. Its second parameter is never read, so the original sets nothing for it.
void sub_000000014056D640(const Visit_1405B12D0& tVisit, std::uint32_t nUnused, C0_1405B12D0& t0, C1_1405B12D0& t1, C2_1405B12D0& t2, C3_1405B12D0& t3);   // 0x000000014056D640

struct Visit_1405B12D0
{
    void* aCaptures[8];

    void operator()(C0_1405B12D0& t0, C1_1405B12D0& t1, C2_1405B12D0& t2, C3_1405B12D0& t3) const
    {
        sub_000000014056D640(*this, 0, t0, t1, t2, t3);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1405B12D0 { int aData[28]; };
struct C1_1405B12D0 { int aData[52]; };
struct C2_1405B12D0 { int aData[4]; };
struct C3_1405B12D0 { int aData[24]; };
struct X0_1405B12D0 { int nUnused; };

// 0x00000001405B12D0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405B12D0>, C0_1405B12D0, C1_1405B12D0, C2_1405B12D0, C3_1405B12D0>::traverse<C1_1405B12D0, Visit_1405B12D0>(Visit_1405B12D0) const;
