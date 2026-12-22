// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140964340 { int aData[52]; };
struct C1_140964340 { int aData[19]; };
struct E2_140964340 {};

void sub_000000014095EB50(void* p0, const C0_140964340& t0, C1_140964340& t1, void* p3, void* p4, void* p5, bool b6, bool b7);   // 0x000000014095EB50

struct Visit_140964340
{
    void* p0;                           // 0x00
    void* p1;                           // 0x08
    void* p2;                           // 0x10
    void* p3;                           // 0x18

    void operator()(entt::entity, const C0_140964340& t0, C1_140964340& t1) const
    {
        sub_000000014095EB50(p0, t0, t1, p1, p2, p3, false, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_140964340 { int nUnused; };

// 0x0000000140964340
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140964340>, const C0_140964340, C1_140964340, const E2_140964340>::traverse<C1_140964340, Visit_140964340>(Visit_140964340) const;
