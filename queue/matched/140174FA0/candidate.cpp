// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the
// visit of the entities that have both components and passes them to the search closure.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct Transform_140174FA0;
struct Entity_140174FA0;

struct Closure_140176CC0
{
    void* aCaptures[6];

    __declspec(noalias) void operator()(std::tuple<entt::entity, Transform_140174FA0&, Entity_140174FA0&>&& tPack) const;   // 0x0000000140176CC0
    void operator()(entt::entity entity, Transform_140174FA0& t0, Entity_140174FA0& t1) const;
};

namespace std
{
inline void apply(Closure_140176CC0& tVisit, std::tuple<entt::entity, Transform_140174FA0&, Entity_140174FA0&>&& tPack)
{
    tVisit(std::move(tPack));
    // The visit may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Transform_140174FA0 { int aData[52]; };
struct Entity_140174FA0 { int aData[32]; };

// 0x0000000140174FA0
template void entt::basic_view<entt::entity, entt::exclude_t<>, Transform_140174FA0, Entity_140174FA0>::each(Closure_140176CC0) const;
