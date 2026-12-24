// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1405964F0
{
    int a00[0x18];
};
struct Second_1405964F0
{
    int a00[0x4];
};
struct Without0_1405964F0 {};

struct Visit_1405964F0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_1405964F0& tFirst, Second_1405964F0& tSecond) const;   // 0x0000000140572290
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001405964F0
template void entt::basic_view<entt::entity, entt::exclude_t<Without0_1405964F0>, First_1405964F0, Second_1405964F0>::each(Visit_1405964F0) const;
