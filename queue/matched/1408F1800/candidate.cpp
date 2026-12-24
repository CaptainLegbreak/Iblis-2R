// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408F14E0 { int aData[52]; };
struct C1_1408F14E0 { int aData[19]; };
struct E2_1408F14E0 {};

void sub_00000001408EBE80(void* p0, void* p1, void* p2, void* p3, void* p4, void* p5, bool b6, bool b7);   // 0x00000001408EBE80

struct Visit_1408F14E0
{
    void* p0;                           // 0x00
    void* p1;                           // 0x08
    void* p2;                           // 0x10
    void* p3;                           // 0x18

    void operator()(entt::entity, C0_1408F14E0& t0, const C1_1408F14E0& t1) const
    {
        sub_00000001408EBE80(p0, (void*)&t0, (void*)&t1, p1, p2, p3, false, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1408F14E0 { int nUnused; };

// 0x00000001408F1800
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1408F14E0>, C0_1408F14E0, const C1_1408F14E0, const E2_1408F14E0>::traverse<const E2_1408F14E0, Visit_1408F14E0>(Visit_1408F14E0) const;
