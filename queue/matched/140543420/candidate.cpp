// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140543420;
struct C1_140543420;
struct C2_140543420;
struct C3_140543420;

struct Visit_140543420
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_140543420& t0, const C1_140543420& t1, const C2_140543420& t2, C3_140543420& t3) const;   // 0x00000001404FEFE0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_140543420 { int aData[52]; };
struct C1_140543420 { int aData[4]; };
struct C2_140543420 { int aData[148]; };
struct C3_140543420 { int aData[24]; };
struct X0_140543420 { int nUnused; };

// 0x0000000140543420
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140543420>, const C0_140543420, const C1_140543420, const C2_140543420, C3_140543420>::traverse<C3_140543420, Visit_140543420>(Visit_140543420) const;
