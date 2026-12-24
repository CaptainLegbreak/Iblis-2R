// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140546690;
struct C1_140546690;
struct C2_140546690;

struct Visit_140546690
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140546690& t0, C1_140546690& t1, const C2_140546690& t2) const;   // 0x0000000140503660
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140546690 { int aData[24]; };
struct C1_140546690 { int aData[52]; };
struct C2_140546690 { int aData[4]; };
struct E3_140546690 {};
struct X0_140546690 { int nUnused; };

// 0x0000000140546690
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140546690>, const C0_140546690, C1_140546690, const C2_140546690, const E3_140546690>::traverse<C1_140546690, Visit_140546690>(Visit_140546690) const;
