// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_14095B5C0;
struct C1_14095B5C0;
struct C2_14095B5C0;
struct C3_14095B5C0;
struct C4_14095B5C0;
struct C5_14095B5C0;
struct C6_14095B5C0;

struct Visit_14095B5C0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_14095B5C0& t0, const C1_14095B5C0& t1, const C2_14095B5C0& t2, const C3_14095B5C0& t3, const C4_14095B5C0& t4, const C5_14095B5C0& t5, const C6_14095B5C0& t6) const;
};

struct Visitor_14095A350;
struct Item_14095A350;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_000000014095A350(Visitor_14095A350* pThis, const Item_14095A350* pItem);   // 0x000000014095A350

namespace std
{
inline void apply(Visit_14095B5C0& tVisit, std::tuple<entt::entity, const C0_14095B5C0&, const C1_14095B5C0&, const C2_14095B5C0&, const C3_14095B5C0&, const C4_14095B5C0&, const C5_14095B5C0&, const C6_14095B5C0&>&& tPack)
{
    sub_000000014095A350(reinterpret_cast<Visitor_14095A350*>(&tVisit), reinterpret_cast<const Item_14095A350*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_14095B5C0 { int aData[52]; };
struct C1_14095B5C0 { int aData[34]; };
struct C2_14095B5C0 { int aData[1]; };
struct C3_14095B5C0 { int aData[1]; };
struct C4_14095B5C0 { int aData[8]; };
struct C5_14095B5C0 { int aData[1]; };
struct C6_14095B5C0 { int aData[11]; };
struct X0_14095B5C0 { int nUnused; };
struct X1_14095B5C0 { int nUnused; };

// 0x000000014095B5C0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14095B5C0, X1_14095B5C0>, const C0_14095B5C0, const C1_14095B5C0, const C2_14095B5C0, const C3_14095B5C0, const C4_14095B5C0, const C5_14095B5C0, const C6_14095B5C0>::traverse<const C6_14095B5C0, Visit_14095B5C0>(Visit_14095B5C0) const;
