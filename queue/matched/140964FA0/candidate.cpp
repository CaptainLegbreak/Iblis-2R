// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140964FA0;
struct C1_140964FA0;
struct C2_140964FA0;

struct Visit_140964FA0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140964FA0& t0, const C1_140964FA0& t1, const C2_140964FA0& t2) const;
};

struct Visitor_140964930;
struct Item_140964930;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140964930(Visitor_140964930* pThis, const Item_140964930* pItem);   // 0x0000000140964930

namespace std
{
inline void apply(Visit_140964FA0& tVisit, std::tuple<entt::entity, const C0_140964FA0&, const C1_140964FA0&, const C2_140964FA0&>&& tPack)
{
    sub_0000000140964930(reinterpret_cast<Visitor_140964930*>(&tVisit), reinterpret_cast<const Item_140964930*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140964FA0 { int aData[52]; };
struct C1_140964FA0 { int aData[34]; };
struct C2_140964FA0 { int aData[24]; };
struct E3_140964FA0 {};
struct X0_140964FA0 { int nUnused; };
struct X1_140964FA0 { int nUnused; };
struct X2_140964FA0 { int nUnused; };
struct X3_140964FA0 { int nUnused; };
struct X4_140964FA0 { int nUnused; };

// 0x0000000140964FA0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140964FA0, X1_140964FA0, X2_140964FA0, X3_140964FA0, X4_140964FA0>, const C0_140964FA0, const C1_140964FA0, const C2_140964FA0, const E3_140964FA0>::traverse<const E3_140964FA0, Visit_140964FA0>(Visit_140964FA0) const;
