// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1408F5240;
struct C1_1408F5240;
struct C2_1408F5240;
struct C3_1408F5240;

struct Visit_1408F5240
{
    void* aCaptures[8];

    void operator()(entt::entity entity, const C0_1408F5240& t0, const C1_1408F5240& t1, const C2_1408F5240& t2, const C3_1408F5240& t3) const;
};


// std::apply for the visit, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408F4DE0(Visit_1408F5240& tVisit, std::tuple<entt::entity, const C0_1408F5240&, const C1_1408F5240&, const C2_1408F5240&, const C3_1408F5240&>&& tPack);   // 0x00000001408F4DE0

namespace std
{
inline void apply(Visit_1408F5240& tVisit, std::tuple<entt::entity, const C0_1408F5240&, const C1_1408F5240&, const C2_1408F5240&, const C3_1408F5240&>&& tPack)
{
    sub_00000001408F4DE0(tVisit, std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct C0_1408F5240 { int aData[22]; };
struct C1_1408F5240 { int aData[52]; };
struct C2_1408F5240 { int aData[34]; };
struct C3_1408F5240 { int aData[24]; };
struct X0_1408F5240 { int nUnused; };
struct X1_1408F5240 { int nUnused; };
struct X2_1408F5240 { int nUnused; };
struct X3_1408F5240 { int nUnused; };
struct X4_1408F5240 { int nUnused; };
struct X5_1408F5240 { int nUnused; };
struct X6_1408F5240 { int nUnused; };

// 0x00000001408F5240
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1408F5240, X1_1408F5240, X2_1408F5240, X3_1408F5240, X4_1408F5240, X5_1408F5240, X6_1408F5240>, const C0_1408F5240, const C1_1408F5240, const C2_1408F5240, const C3_1408F5240>::traverse<const C2_1408F5240, Visit_1408F5240>(Visit_1408F5240) const;
