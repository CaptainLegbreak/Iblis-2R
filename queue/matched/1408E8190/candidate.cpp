// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408E8190;
struct C1_1408E8190;
struct C2_1408E8190;
struct C3_1408E8190;
struct C4_1408E8190;
struct C5_1408E8190;
struct C6_1408E8190;

struct Visit_1408E8190
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1408E8190& t0, const C1_1408E8190& t1, const C2_1408E8190& t2, const C3_1408E8190& t3, const C4_1408E8190& t4, const C5_1408E8190& t5, const C6_1408E8190& t6) const;
};

struct Visitor_1408E7620;
struct Item_1408E7620;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408E7620(Visitor_1408E7620* pThis, const Item_1408E7620* pItem);   // 0x00000001408E7620

namespace std
{
inline void apply(Visit_1408E8190& tVisit, std::tuple<entt::entity, const C0_1408E8190&, const C1_1408E8190&, const C2_1408E8190&, const C3_1408E8190&, const C4_1408E8190&, const C5_1408E8190&, const C6_1408E8190&>&& tPack)
{
    sub_00000001408E7620(reinterpret_cast<Visitor_1408E7620*>(&tVisit), reinterpret_cast<const Item_1408E7620*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1408E8190 { int aData[52]; };
struct C1_1408E8190 { int aData[34]; };
struct C2_1408E8190 { int aData[1]; };
struct C3_1408E8190 { int aData[1]; };
struct C4_1408E8190 { int aData[8]; };
struct C5_1408E8190 { int aData[1]; };
struct C6_1408E8190 { int aData[11]; };
struct X0_1408E8190 { int nUnused; };
struct X1_1408E8190 { int nUnused; };

// 0x00000001408E8190
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1408E8190, X1_1408E8190>, const C0_1408E8190, const C1_1408E8190, const C2_1408E8190, const C3_1408E8190, const C4_1408E8190, const C5_1408E8190, const C6_1408E8190>::traverse<const C4_1408E8190, Visit_1408E8190>(Visit_1408E8190) const;
