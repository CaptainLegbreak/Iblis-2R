// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408F2010;
struct C1_1408F2010;
struct C2_1408F2010;

struct Visit_1408F2010
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1408F2010& t0, const C1_1408F2010& t1, C2_1408F2010& t2) const;
};

struct Visitor_1408F1C60;
struct Item_1408F1C60;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408F1C60(Visitor_1408F1C60* pThis, const Item_1408F1C60* pItem);   // 0x00000001408F1C60

namespace std
{
inline void apply(Visit_1408F2010& tVisit, std::tuple<entt::entity, const C0_1408F2010&, const C1_1408F2010&, C2_1408F2010&>&& tPack)
{
    sub_00000001408F1C60(reinterpret_cast<Visitor_1408F1C60*>(&tVisit), reinterpret_cast<const Item_1408F1C60*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1408F2010 { int aData[52]; };
struct C1_1408F2010 { int aData[34]; };
struct C2_1408F2010 { int aData[24]; };
struct E3_1408F2010 {};
struct X0_1408F2010 { int nUnused; };
struct X1_1408F2010 { int nUnused; };
struct X2_1408F2010 { int nUnused; };
struct X3_1408F2010 { int nUnused; };
struct X4_1408F2010 { int nUnused; };

// 0x00000001408F2010
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1408F2010, X1_1408F2010, X2_1408F2010, X3_1408F2010, X4_1408F2010>, const C0_1408F2010, const C1_1408F2010, C2_1408F2010, const E3_1408F2010>::traverse<C2_1408F2010, Visit_1408F2010>(Visit_1408F2010) const;
