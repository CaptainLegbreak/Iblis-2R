// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140546890;
struct C1_140546890;
struct C2_140546890;

struct Visit_140546890
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140546890& t0, const C1_140546890& t1, C2_140546890& t2) const;   // 0x0000000140503660
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140546890 { int aData[24]; };
struct C1_140546890 { int aData[52]; };
struct C2_140546890 { int aData[4]; };
struct E3_140546890 {};
struct X0_140546890 { int nUnused; };

// 0x0000000140546890
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140546890>, const C0_140546890, const C1_140546890, C2_140546890, const E3_140546890>::traverse<C2_140546890, Visit_140546890>(Visit_140546890) const;
