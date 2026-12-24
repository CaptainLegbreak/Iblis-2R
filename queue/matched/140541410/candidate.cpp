// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140541410;
struct C1_140541410;
struct C2_140541410;
struct C3_140541410;
struct C4_140541410;
struct C5_140541410;

struct Visit_140541410
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140541410& t0, const C1_140541410& t1, const C2_140541410& t2, C3_140541410& t3, const C4_140541410& t4, const C5_140541410& t5) const;   // 0x00000001404FDB30
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140541410 { int aData[54]; };
struct C1_140541410 { int aData[52]; };
struct C2_140541410 { int aData[52]; };
struct C3_140541410 { int aData[4]; };
struct C4_140541410 { int aData[148]; };
struct C5_140541410 { int aData[24]; };
struct X0_140541410 { int nUnused; };

// 0x0000000140541410
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140541410>, const C0_140541410, const C1_140541410, const C2_140541410, C3_140541410, const C4_140541410, const C5_140541410>::traverse<C3_140541410, Visit_140541410>(Visit_140541410) const;
