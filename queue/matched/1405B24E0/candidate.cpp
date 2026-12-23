// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405B2100 { int aData[34]; };
struct C1_1405B2100 { int aData[52]; };
struct C2_1405B2100 { int aData[202]; };
struct C3_1405B24E0
{
    void* pUnknown00;                   // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140601E60(C0_1405B2100& tFirst, void* pValue, const C1_1405B2100& t1, const C2_1405B2100& t2);   // 0x0000000140601E60

struct Visit_1405B24E0
{
    void* aCaptures[8];

    void operator()(entt::entity, const C0_1405B2100& t0, const C1_1405B2100& t1, C2_1405B2100& t2, const C3_1405B24E0& t3) const
    {
        sub_0000000140601E60((C0_1405B2100&)t0, t3.pValue, t1, (const C2_1405B2100&)t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1405B24E0 { int nUnused; };

// 0x00000001405B24E0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405B24E0>, const C0_1405B2100, const C1_1405B2100, C2_1405B2100, const C3_1405B24E0>::traverse<C2_1405B2100, Visit_1405B24E0>(Visit_1405B24E0) const;
