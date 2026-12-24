// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_14084D090;
struct C1_14084D090;
struct C2_14084D090;
struct C3_14084D090;
struct C4_14084D090;
struct C5_14084D090;

struct Visit_14084D090
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_14084D090& t0, const C1_14084D090& t1, const C2_14084D090& t2, const C3_14084D090& t3, const C4_14084D090& t4, const C5_14084D090& t5) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_000000014084C070(Visit_14084D090& tVisit, std::tuple<entt::entity, const C0_14084D090&, const C1_14084D090&, const C2_14084D090&, const C3_14084D090&, const C4_14084D090&, const C5_14084D090&>&& tPack);   // 0x000000014084C070

namespace std
{
inline void apply(Visit_14084D090& tVisit, std::tuple<entt::entity, const C0_14084D090&, const C1_14084D090&, const C2_14084D090&, const C3_14084D090&, const C4_14084D090&, const C5_14084D090&>&& tPack)
{
    sub_000000014084C070(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_14084D090 { int aData[34]; };
struct C1_14084D090 { int aData[52]; };
struct C2_14084D090 { int aData[1]; };
struct C3_14084D090 { int aData[8]; };
struct C4_14084D090 { int aData[1]; };
struct C5_14084D090 { int aData[11]; };
struct X0_14084D090 { int nUnused; };
struct X1_14084D090 { int nUnused; };
struct X2_14084D090 { int nUnused; };
struct X3_14084D090 { int nUnused; };
struct X4_14084D090 { int nUnused; };

// 0x000000014084D090
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14084D090, X1_14084D090, X2_14084D090, X3_14084D090, X4_14084D090>, const C0_14084D090, const C1_14084D090, const C2_14084D090, const C3_14084D090, const C4_14084D090, const C5_14084D090>::traverse<const C5_14084D090, Visit_14084D090>(Visit_14084D090) const;
