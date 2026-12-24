// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them to the visit's own function.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct First_1409136B0 { int aData[88]; };
struct Second_1409136B0 { int aData[52]; };

struct Visit_1409136B0
{
    void* aCaptures[7];

    // noalias (non-original): link-time code generation knew that it keeps no pointer to its captures.
    __declspec(noalias) void operator()(entt::entity nEntity, First_1409136B0& tFirst, Second_1409136B0& tSecond) const;   // 0x0000000140914960
};

namespace std
{
inline void apply(Visit_1409136B0& tVisit, std::tuple<entt::entity, First_1409136B0&, Second_1409136B0&>&& tPack)
{
    // The visit doesn't read the entity, and the original doesn't pass it.
    tVisit(entt::entity(0), std::get<1>(tPack), std::get<2>(tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001409136B0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1409136B0, Second_1409136B0>::each(Visit_1409136B0) const;
