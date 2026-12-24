// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them to the visit's own function.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct First_1408C3FA0 { int aData[52]; };
struct Second_1408C3FA0 { int aData[12]; };

struct Visit_1408C3FA0
{
    void* aCaptures[2];

    // noalias (non-original): link-time code generation knew that it keeps no pointer to its captures.
    __declspec(noalias) void operator()(entt::entity nEntity, First_1408C3FA0& tFirst, Second_1408C3FA0& tSecond) const;   // 0x00000001408D0080
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001408C3FA0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408C3FA0, Second_1408C3FA0>::each(Visit_1408C3FA0) const;
