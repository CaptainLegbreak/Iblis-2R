// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140968BF0;
struct C1_140968BF0;
struct C2_140968BF0;

struct Visit_140968BF0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140968BF0& t0, const C1_140968BF0& t1, const C2_140968BF0& t2) const;
};

struct Visitor_140968890;
struct Candidate_140968890;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140968890(Visitor_140968890* pThis, const Candidate_140968890* pCandidate);   // 0x0000000140968890

namespace std
{
inline void apply(Visit_140968BF0& tVisit, std::tuple<entt::entity, const C0_140968BF0&, const C1_140968BF0&, const C2_140968BF0&>&& tPack)
{
    sub_0000000140968890(reinterpret_cast<Visitor_140968890*>(&tVisit), reinterpret_cast<const Candidate_140968890*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140968BF0 { int aData[52]; };
struct C1_140968BF0 { int aData[34]; };
struct C2_140968BF0 { int aData[24]; };
struct X0_140968BF0 { int nUnused; };
struct X1_140968BF0 { int nUnused; };
struct X2_140968BF0 { int nUnused; };
struct X3_140968BF0 { int nUnused; };
struct X4_140968BF0 { int nUnused; };

// 0x0000000140968BF0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140968BF0, X1_140968BF0, X2_140968BF0, X3_140968BF0, X4_140968BF0>, const C0_140968BF0, const C1_140968BF0, const C2_140968BF0>::traverse<const C2_140968BF0, Visit_140968BF0>(Visit_140968BF0) const;
