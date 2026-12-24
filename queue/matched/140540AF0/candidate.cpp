// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140540AF0;
struct C1_140540AF0;
struct C2_140540AF0;
struct C3_140540AF0;
struct C4_140540AF0;
struct C5_140540AF0;

struct Visit_140540AF0
{
    void* aCaptures[8];

    void operator()(entt::entity entity, C0_140540AF0& t0, const C1_140540AF0& t1, const C2_140540AF0& t2, const C3_140540AF0& t3, const C4_140540AF0& t4, const C5_140540AF0& t5) const;   // 0x00000001404FDB30
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140540AF0 { int aData[54]; };
struct C1_140540AF0 { int aData[52]; };
struct C2_140540AF0 { int aData[52]; };
struct C3_140540AF0 { int aData[4]; };
struct C4_140540AF0 { int aData[148]; };
struct C5_140540AF0 { int aData[24]; };
struct X0_140540AF0 { int nUnused; };

// 0x0000000140540AF0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140540AF0>, C0_140540AF0, const C1_140540AF0, const C2_140540AF0, const C3_140540AF0, const C4_140540AF0, const C5_140540AF0>::traverse<C0_140540AF0, Visit_140540AF0>(Visit_140540AF0) const;
