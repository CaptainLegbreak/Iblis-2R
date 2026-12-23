// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405B2FD0 { int aData[202]; };
struct C1_1405B2FD0 { int aData[148]; };
struct C2_1405B2FD0 { int aData[52]; };
struct C3_1405B2FD0 { int aData[24]; };
struct C4_1405B2FD0 { int aData[4]; };

// Arguments 0 and 1 are unused (LTCG drops the setup); what the caller passed there is not known.
void sub_000000014056E0A0(void* pUnused0, void* pUnused1, C0_1405B2FD0& t0, const C1_1405B2FD0& t1, const C2_1405B2FD0& t2, const C3_1405B2FD0& t3, const C4_1405B2FD0& t4);   // 0x000000014056E0A0

struct Visit_1405B36F0
{
    void* aCaptures[8];

    void operator()(entt::entity, const C0_1405B2FD0& t0, const C1_1405B2FD0& t1, const C2_1405B2FD0& t2, C3_1405B2FD0& t3, const C4_1405B2FD0& t4) const
    {
        sub_000000014056E0A0((void*)&t4, nullptr, (C0_1405B2FD0&)t0, t1, t2, (const C3_1405B2FD0&)t3, t4);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1405B36F0 { int nUnused; };

// 0x00000001405B36F0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405B36F0>, const C0_1405B2FD0, const C1_1405B2FD0, const C2_1405B2FD0, C3_1405B2FD0, const C4_1405B2FD0>::traverse<C3_1405B2FD0, Visit_1405B36F0>(Visit_1405B36F0) const;
