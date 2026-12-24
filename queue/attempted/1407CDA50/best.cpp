// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1407CD890 { int nUnused; };
struct C1_1407CD890 { int aData[24]; };
struct C2_1407CD890 {};
struct X0_1407CD890 { int nUnused; };
struct X1_1407CD890 { int nUnused; };
struct X2_1407CD890 { int nUnused; };

struct System_1407CD0C0;
void sub_00000001407CD0C0(System_1407CD0C0* pSystem, entt::entity nEntity, void* pUnused, C1_1407CD890& tComponent);   // 0x00000001407CD0C0

// The functor is the system itself, by address.
struct Visit_1407CD890
{
    System_1407CD0C0* pSystem;              // 0x00

    void operator()(entt::entity nEntity, C0_1407CD890&, C1_1407CD890& tComponent) const
    {
        // non-original: the first component is what the third argument is; the callee never reads it
        sub_00000001407CD0C0(pSystem, nEntity, nullptr, tComponent);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001407CDA50
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1407CD890, X1_1407CD890, X2_1407CD890>, C0_1407CD890, C1_1407CD890, C2_1407CD890>::traverse<C1_1407CD890, Visit_1407CD890>(Visit_1407CD890) const;
