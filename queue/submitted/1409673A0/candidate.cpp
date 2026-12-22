// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1409673A0;
struct C1_1409673A0;
struct C2_1409673A0;
struct C3_1409673A0;

struct Visit_1409673A0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1409673A0& t0, const C1_1409673A0& t1, const C2_1409673A0& t2, const C3_1409673A0& t3) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140966B10(Visit_1409673A0& tVisit, std::tuple<entt::entity, const C0_1409673A0&, const C1_1409673A0&, const C2_1409673A0&, const C3_1409673A0&>&& tPack);   // 0x0000000140966B10

namespace std
{
inline void apply(Visit_1409673A0& tVisit, std::tuple<entt::entity, const C0_1409673A0&, const C1_1409673A0&, const C2_1409673A0&, const C3_1409673A0&>&& tPack)
{
    sub_0000000140966B10(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1409673A0 { int aData[52]; };
struct C1_1409673A0 { int aData[34]; };
struct C2_1409673A0 { int aData[11]; };
struct C3_1409673A0 { int aData[24]; };
struct X0_1409673A0 { int nUnused; };
struct X1_1409673A0 { int nUnused; };
struct X2_1409673A0 { int nUnused; };
struct X3_1409673A0 { int nUnused; };
struct X4_1409673A0 { int nUnused; };
struct X5_1409673A0 { int nUnused; };
struct X6_1409673A0 { int nUnused; };
struct X7_1409673A0 { int nUnused; };

// 0x00000001409673A0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1409673A0, X1_1409673A0, X2_1409673A0, X3_1409673A0, X4_1409673A0, X5_1409673A0, X6_1409673A0, X7_1409673A0>, const C0_1409673A0, const C1_1409673A0, const C2_1409673A0, const C3_1409673A0>::traverse<const C3_1409673A0, Visit_1409673A0>(Visit_1409673A0) const;
