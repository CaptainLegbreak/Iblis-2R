// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140964A00;
struct C1_140964A00;
struct C2_140964A00;

struct Visit_140964A00
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140964A00& t0, C1_140964A00& t1, const C2_140964A00& t2) const;
};

struct Visitor_140964930;
struct Item_140964930;

// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140964930(Visitor_140964930* pThis, const Item_140964930* pItem);   // 0x0000000140964930

namespace std
{
inline void apply(Visit_140964A00& tVisit, std::tuple<entt::entity, const C0_140964A00&, C1_140964A00&, const C2_140964A00&>&& tPack)
{
    sub_0000000140964930(reinterpret_cast<Visitor_140964930*>(&tVisit), reinterpret_cast<const Item_140964930*>(&tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140964A00 { int aData[52]; };
struct C1_140964A00 { int aData[34]; };
struct C2_140964A00 { int aData[24]; };
struct E3_140964A00 {};
struct X0_140964A00 { int nUnused; };
struct X1_140964A00 { int nUnused; };
struct X2_140964A00 { int nUnused; };
struct X3_140964A00 { int nUnused; };
struct X4_140964A00 { int nUnused; };

// 0x0000000140964A00
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140964A00, X1_140964A00, X2_140964A00, X3_140964A00, X4_140964A00>, const C0_140964A00, C1_140964A00, const C2_140964A00, const E3_140964A00>::traverse<C1_140964A00, Visit_140964A00>(Visit_140964A00) const;
