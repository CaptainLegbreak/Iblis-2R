// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140541710;
struct C1_140541710;
struct C2_140541710;
struct C3_140541710;
struct C4_140541710;
struct C5_140541710;

struct Visit_140541710
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140541710& t0, const C1_140541710& t1, const C2_140541710& t2, const C3_140541710& t3, C4_140541710& t4, const C5_140541710& t5) const;   // 0x00000001404FDB30
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140541710 { int aData[54]; };
struct C1_140541710 { int aData[52]; };
struct C2_140541710 { int aData[52]; };
struct C3_140541710 { int aData[4]; };
struct C4_140541710 { int aData[148]; };
struct C5_140541710 { int aData[24]; };
struct X0_140541710 { int nUnused; };

// 0x0000000140541710
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140541710>, const C0_140541710, const C1_140541710, const C2_140541710, const C3_140541710, C4_140541710, const C5_140541710>::traverse<C4_140541710, Visit_140541710>(Visit_140541710) const;
