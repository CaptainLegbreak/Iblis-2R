// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140963FF0;
struct C1_140963FF0;
struct C2_140963FF0;

struct Visit_140963FF0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140963FF0& t0, const C1_140963FF0& t1, const C2_140963FF0& t2) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140963B50(Visit_140963FF0& tVisit, std::tuple<entt::entity, const C0_140963FF0&, const C1_140963FF0&, const C2_140963FF0&>&& tPack);   // 0x0000000140963B50

namespace std
{
inline void apply(Visit_140963FF0& tVisit, std::tuple<entt::entity, const C0_140963FF0&, const C1_140963FF0&, const C2_140963FF0&>&& tPack)
{
    sub_0000000140963B50(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140963FF0 { int aData[52]; };
struct C1_140963FF0 { int aData[19]; };
struct C2_140963FF0 { int aData[6]; };
struct E3_140963FF0 {};

// 0x0000000140963FF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const C0_140963FF0, const C1_140963FF0, const C2_140963FF0, const E3_140963FF0>::traverse<const E3_140963FF0, Visit_140963FF0>(Visit_140963FF0) const;
