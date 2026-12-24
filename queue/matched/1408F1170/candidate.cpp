// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408F1170;
struct C1_1408F1170;
struct C2_1408F1170;

struct Visit_1408F1170
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1408F1170& t0, const C1_1408F1170& t1, C2_1408F1170& t2) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408F0E80(Visit_1408F1170& tVisit, std::tuple<entt::entity, const C0_1408F1170&, const C1_1408F1170&, C2_1408F1170&>&& tPack);   // 0x00000001408F0E80

namespace std
{
inline void apply(Visit_1408F1170& tVisit, std::tuple<entt::entity, const C0_1408F1170&, const C1_1408F1170&, C2_1408F1170&>&& tPack)
{
    sub_00000001408F0E80(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1408F1170 { int aData[52]; };
struct C1_1408F1170 { int aData[19]; };
struct C2_1408F1170 { int aData[6]; };
struct E3_1408F1170 {};

// 0x00000001408F1170
template void entt::basic_view<entt::entity, entt::exclude_t<>, const C0_1408F1170, const C1_1408F1170, C2_1408F1170, const E3_1408F1170>::traverse<C2_1408F1170, Visit_1408F1170>(Visit_1408F1170) const;
