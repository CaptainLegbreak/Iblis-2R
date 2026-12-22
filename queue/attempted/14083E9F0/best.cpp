// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_14083E9F0 { int nUnused; };
struct C1_14083E9F0 { int aData[24]; };
struct C2_14083E9F0 {};
struct X0_14083E9F0 { int nUnused; };
struct X1_14083E9F0 { int nUnused; };
struct X2_14083E9F0 { int nUnused; };

struct Visit_14083E9F0;
void sub_000000014083E220(const Visit_14083E9F0* pVisit, entt::entity nEntity, void* pUnused, C1_14083E9F0& tComponent);   // 0x000000014083E220

// The functor: what it captured, and a body of its own (0x000000014083E220).
struct Visit_14083E9F0
{
    void* aCaptured[3];                     // 0x00

    void operator()(entt::entity nEntity, C0_14083E9F0&, C1_14083E9F0& tComponent) const
    {
        // non-original: the first component is what the third argument is; the callee never reads it
        sub_000000014083E220(this, nEntity, nullptr, tComponent);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x000000014083E9F0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_14083E9F0, X1_14083E9F0, X2_14083E9F0>, C0_14083E9F0, C1_14083E9F0, C2_14083E9F0>::traverse<C0_14083E9F0, Visit_14083E9F0>(Visit_14083E9F0) const;
