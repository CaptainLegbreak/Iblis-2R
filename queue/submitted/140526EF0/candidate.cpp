// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::each: calls the functor for every entity that has all the
// components; the walks over the last two pools are functions of their own.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140526EF0 { int aData[4]; };
struct C1_140526EF0 { int aData[1]; };
struct C2_140526EF0 { int aData[3]; };
struct E3_140526EF0 {};

struct Visit_140526EF0;
// Arguments 1 and 3 are unused (LTCG drops the setup); what the caller passed there is not known.
void sub_00000001404FFD00(const Visit_140526EF0* pThis, void* pUnused1, C0_140526EF0& t0, void* pUnused3, C2_140526EF0& t2);   // 0x00000001404FFD00
// iblis: differs the same object, seen through the types this unit names

struct Visit_140526EF0
{
    void* pCapture;

    void operator()(entt::entity, C0_140526EF0& t0, const C1_140526EF0&, C2_140526EF0& t2) const
    {
        sub_00000001404FFD00(this, nullptr, t0, nullptr, t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The walks over the third and the fourth pool: basic_view::traverse, two instances that the original keeps out of line.
void sub_00000001405450E0(const void* pView, Visit_140526EF0 tVisit);   // 0x00000001405450E0
void sub_0000000140545240(const void* pView, Visit_140526EF0 tVisit);   // 0x0000000140545240
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140526EF0, const C1_140526EF0, C2_140526EF0, const E3_140526EF0>::traverse<C2_140526EF0, Visit_140526EF0>(Visit_140526EF0 tVisit) const { sub_00000001405450E0(this, tVisit); }
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140526EF0, const C1_140526EF0, C2_140526EF0, const E3_140526EF0>::traverse<const E3_140526EF0, Visit_140526EF0>(Visit_140526EF0 tVisit) const { sub_0000000140545240(this, tVisit); }

// 0x0000000140526EF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140526EF0, const C1_140526EF0, C2_140526EF0, const E3_140526EF0>::each(Visit_140526EF0) const;
