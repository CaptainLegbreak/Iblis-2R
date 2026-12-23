// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct E0_14083ED70 {};
struct C1_14083E9F0 { int aData[24]; };
struct E2_14083ED70 {};

struct Visit_14083E9F0;
// Argument 2 is unused (LTCG drops the setup); what the caller passed there is not known.
void sub_000000014083E220(const Visit_14083E9F0* pThis, entt::entity entity, void* pUnused2, const C1_14083E9F0& t1);   // 0x000000014083E220

struct Visit_14083E9F0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C1_14083E9F0& t1) const
    {
        sub_000000014083E220(this, entity, nullptr, t1);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_14083ED70 { int nUnused; };
struct X1_14083ED70 { int nUnused; };
struct X2_14083ED70 { int nUnused; };

// 0x000000014083ED70
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14083ED70, X1_14083ED70, X2_14083ED70>, const E0_14083ED70, const C1_14083E9F0, const E2_14083ED70>::traverse<const E2_14083ED70, Visit_14083E9F0>(Visit_14083E9F0) const;
