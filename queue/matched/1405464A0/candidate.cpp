// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405464A0;
struct C1_1405464A0;
struct C2_1405464A0;

struct Visit_1405464A0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, C0_1405464A0& t0, const C1_1405464A0& t1, const C2_1405464A0& t2) const;   // 0x0000000140503660
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1405464A0 { int aData[24]; };
struct C1_1405464A0 { int aData[52]; };
struct C2_1405464A0 { int aData[4]; };
struct E3_1405464A0 {};
struct X0_1405464A0 { int nUnused; };

// 0x00000001405464A0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405464A0>, C0_1405464A0, const C1_1405464A0, const C2_1405464A0, const E3_1405464A0>::traverse<C0_1405464A0, Visit_1405464A0>(Visit_1405464A0) const;
