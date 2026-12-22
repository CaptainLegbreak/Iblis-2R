// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408BDE10;
struct C1_1408BDE10;
struct C2_1408BDE10;
struct C3_1408BDE10;
struct C4_1408BDE10;
struct C5_1408BDE10;

struct Visit_1408BDE10
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1408BDE10& t0, const C1_1408BDE10& t1, const C2_1408BDE10& t2, const C3_1408BDE10& t3, const C4_1408BDE10& t4, const C5_1408BDE10& t5) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408BD570(Visit_1408BDE10& tVisit, std::tuple<entt::entity, const C0_1408BDE10&, const C1_1408BDE10&, const C2_1408BDE10&, const C3_1408BDE10&, const C4_1408BDE10&, const C5_1408BDE10&>&& tPack);   // 0x00000001408BD570

namespace std
{
inline void apply(Visit_1408BDE10& tVisit, std::tuple<entt::entity, const C0_1408BDE10&, const C1_1408BDE10&, const C2_1408BDE10&, const C3_1408BDE10&, const C4_1408BDE10&, const C5_1408BDE10&>&& tPack)
{
    sub_00000001408BD570(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1408BDE10 { int aData[34]; };
struct C1_1408BDE10 { int aData[52]; };
struct C2_1408BDE10 { int aData[1]; };
struct C3_1408BDE10 { int aData[8]; };
struct C4_1408BDE10 { int aData[1]; };
struct C5_1408BDE10 { int aData[11]; };
struct X0_1408BDE10 { int nUnused; };
struct X1_1408BDE10 { int nUnused; };
struct X2_1408BDE10 { int nUnused; };
struct X3_1408BDE10 { int nUnused; };
struct X4_1408BDE10 { int nUnused; };

// 0x00000001408BDE10
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1408BDE10, X1_1408BDE10, X2_1408BDE10, X3_1408BDE10, X4_1408BDE10>, const C0_1408BDE10, const C1_1408BDE10, const C2_1408BDE10, const C3_1408BDE10, const C4_1408BDE10, const C5_1408BDE10>::traverse<const C3_1408BDE10, Visit_1408BDE10>(Visit_1408BDE10) const;
