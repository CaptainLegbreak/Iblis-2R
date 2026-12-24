// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::each: calls the functor for every entity that has all the
// components; the walks over the last two pools are functions of their own.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140595820 { int aData[4]; };
struct C1_140595820 { int aData[1]; };
struct C2_140595820 { int aData[3]; };
struct E3_140595820 {};

struct Visit_140595820;
// Arguments 1 and 3 are unused (LTCG drops the setup); what the caller passed there is not known.
void sub_000000014056E6D0(const Visit_140595820* pThis, void* pUnused1, C0_140595820& t0, void* pUnused3, C2_140595820& t2);   // 0x000000014056E6D0
// iblis: differs the same object, seen through the types this unit names

struct Visit_140595820
{
    void* pCapture;

    void operator()(entt::entity, C0_140595820& t0, const C1_140595820&, C2_140595820& t2) const
    {
        sub_000000014056E6D0(this, nullptr, t0, nullptr, t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The walks over the third and the fourth pool: basic_view::traverse, two instances that the original keeps out of line.
void sub_00000001405B3BB0(const void* pView, Visit_140595820 tVisit);   // 0x00000001405B3BB0
void sub_00000001405B3D10(const void* pView, Visit_140595820 tVisit);   // 0x00000001405B3D10
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140595820, const C1_140595820, C2_140595820, const E3_140595820>::traverse<C2_140595820, Visit_140595820>(Visit_140595820 tVisit) const { sub_00000001405B3BB0(this, tVisit); }
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140595820, const C1_140595820, C2_140595820, const E3_140595820>::traverse<const E3_140595820, Visit_140595820>(Visit_140595820 tVisit) const { sub_00000001405B3D10(this, tVisit); }

// 0x0000000140595820
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140595820, const C1_140595820, C2_140595820, const E3_140595820>::each(Visit_140595820) const;
