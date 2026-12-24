// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140542610 { int aData[28]; };
struct C1_140542610 { int aData[52]; };
struct C2_140542610 { int aData[4]; };
struct C3_140542610 { int aData[24]; };

struct Visit_140542610;
// Argument 1 is unused (LTCG drops the setup); what the caller passed there is not known.
void sub_00000001404FEC50(const Visit_140542610* pThis, void* pUnused1, C0_140542610& t0, const C1_140542610& t1, const C2_140542610& t2, const C3_140542610& t3);   // 0x00000001404FEC50

struct Visit_140542610
{
    void* aCaptures[8];

    void operator()(entt::entity, const C0_140542610& t0, C1_140542610& t1, const C2_140542610& t2, const C3_140542610& t3) const
    {
        sub_00000001404FEC50(this, nullptr, (C0_140542610&)t0, (const C1_140542610&)t1, t2, t3);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_140542800 { int nUnused; };

// 0x0000000140542800
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140542800>, const C0_140542610, C1_140542610, const C2_140542610, const C3_140542610>::traverse<C1_140542610, Visit_140542610>(Visit_140542610) const;
