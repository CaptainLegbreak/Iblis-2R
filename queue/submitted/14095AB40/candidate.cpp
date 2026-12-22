// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_14095AB40;
struct C1_14095AB40;
struct C2_14095AB40;
struct C3_14095AB40;
struct C4_14095AB40;
struct C5_14095AB40;
struct C6_14095AB40;

struct Visit_14095AB40
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_14095AB40& t0, const C1_14095AB40& t1, const C2_14095AB40& t2, const C3_14095AB40& t3, const C4_14095AB40& t4, const C5_14095AB40& t5, const C6_14095AB40& t6) const;
};

struct Visitor_14095A350;
struct Item_14095A350;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_000000014095A350(Visitor_14095A350* pThis, const Item_14095A350* pItem);   // 0x000000014095A350

namespace std
{
inline void apply(Visit_14095AB40& tVisit, std::tuple<entt::entity, const C0_14095AB40&, const C1_14095AB40&, const C2_14095AB40&, const C3_14095AB40&, const C4_14095AB40&, const C5_14095AB40&, const C6_14095AB40&>&& tPack)
{
    sub_000000014095A350(reinterpret_cast<Visitor_14095A350*>(&tVisit), reinterpret_cast<const Item_14095A350*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_14095AB40 { int aData[52]; };
struct C1_14095AB40 { int aData[34]; };
struct C2_14095AB40 { int aData[1]; };
struct C3_14095AB40 { int aData[1]; };
struct C4_14095AB40 { int aData[8]; };
struct C5_14095AB40 { int aData[1]; };
struct C6_14095AB40 { int aData[11]; };
struct X0_14095AB40 { int nUnused; };
struct X1_14095AB40 { int nUnused; };

// 0x000000014095AB40
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14095AB40, X1_14095AB40>, const C0_14095AB40, const C1_14095AB40, const C2_14095AB40, const C3_14095AB40, const C4_14095AB40, const C5_14095AB40, const C6_14095AB40>::traverse<const C3_14095AB40, Visit_14095AB40>(Visit_14095AB40) const;
