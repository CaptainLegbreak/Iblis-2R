// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct E0_1407CDC10 {};
struct C1_1407CD890 { int aData[24]; };
struct E2_1407CDC10 {};

struct Visit_1407CD890;
// Argument 2 is unused (LTCG drops the setup); what the caller passed there is not known.
void sub_00000001407CD0C0(const Visit_1407CD890* pThis, entt::entity entity, void* pUnused2, const C1_1407CD890& t1);   // 0x00000001407CD0C0

struct Visit_1407CD890
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C1_1407CD890& t1) const
    {
        sub_00000001407CD0C0(this, entity, nullptr, t1);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1407CDC10 { int nUnused; };
struct X1_1407CDC10 { int nUnused; };
struct X2_1407CDC10 { int nUnused; };

// 0x00000001407CDC10
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1407CDC10, X1_1407CDC10, X2_1407CDC10>, const E0_1407CDC10, const C1_1407CD890, const E2_1407CDC10>::traverse<const E2_1407CDC10, Visit_1407CD890>(Visit_1407CD890) const;
