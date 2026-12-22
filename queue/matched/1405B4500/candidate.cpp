// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405B4500;
struct C1_1405B4500;
struct C2_1405B4500;

struct Visit_1405B4500
{
    void* aCaptures[1];

    void operator()(entt::entity entity, const C0_1405B4500& t0, const C1_1405B4500& t1, const C2_1405B4500& t2) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001405B4040(Visit_1405B4500& tVisit, std::tuple<entt::entity, const C0_1405B4500&, const C1_1405B4500&, const C2_1405B4500&>&& tPack);   // 0x00000001405B4040

namespace std
{
inline void apply(Visit_1405B4500& tVisit, std::tuple<entt::entity, const C0_1405B4500&, const C1_1405B4500&, const C2_1405B4500&>&& tPack)
{
    sub_00000001405B4040(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1405B4500 { int aData[4]; };
struct C1_1405B4500 { int aData[12]; };
struct C2_1405B4500 { int aData[3]; };
struct E3_1405B4500 {};

// 0x00000001405B4500
template void entt::basic_view<entt::entity, entt::exclude_t<>, const C0_1405B4500, const C1_1405B4500, const C2_1405B4500, const E3_1405B4500>::traverse<const E3_1405B4500, Visit_1405B4500>(Visit_1405B4500) const;
