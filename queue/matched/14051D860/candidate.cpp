// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them to the visit's own function.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct First_14051D860 { void* p; };
struct Second_14051D860 { int aData[52]; };

struct Visit_14051D860
{
    void* aCaptures[2];

    // noalias (non-original): link-time code generation knew that it keeps no pointer to its captures.
    __declspec(noalias) void operator()(entt::entity nEntity, First_14051D860& tFirst, Second_14051D860& tSecond) const;   // 0x00000001404E5910
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x000000014051D860
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_14051D860, Second_14051D860>::each(Visit_14051D860) const;
