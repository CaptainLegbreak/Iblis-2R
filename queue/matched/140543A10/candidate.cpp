// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140543630 { int aData[34]; };
struct C1_140543630 { int aData[52]; };
struct C2_140543630 { int aData[202]; };
struct C3_140543A10
{
    void* pUnknown00;                   // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140592FA0(C0_140543630& tFirst, void* pValue, const C1_140543630& t1, const C2_140543630& t2);   // 0x0000000140592FA0

struct Visit_140543A10
{
    void* aCaptures[8];

    void operator()(entt::entity, const C0_140543630& t0, const C1_140543630& t1, C2_140543630& t2, const C3_140543A10& t3) const
    {
        sub_0000000140592FA0((C0_140543630&)t0, t3.pValue, t1, (const C2_140543630&)t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_140543A10 { int nUnused; };

// 0x0000000140543A10
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140543A10>, const C0_140543630, const C1_140543630, C2_140543630, const C3_140543A10>::traverse<C2_140543630, Visit_140543A10>(Visit_140543A10) const;
