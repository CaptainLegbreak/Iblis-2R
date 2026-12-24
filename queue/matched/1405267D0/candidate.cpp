// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1405267D0
{
    int a00[0x34];
};
struct Second_1405267D0
{
    int a00[0x2];
};
struct Third_1405267D0 {};

struct Visit_1405267D0
{
    void* p00;                                 // 0x00

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_1405267D0& tFirst, Second_1405267D0& tSecond) const;   // 0x0000000140540780
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001405267D0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1405267D0, Second_1405267D0, Third_1405267D0>::each(Visit_1405267D0) const;
