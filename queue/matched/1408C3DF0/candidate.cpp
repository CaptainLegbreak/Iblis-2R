// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408C3DF0
{
    int a00[0xc];
};
struct Second_1408C3DF0
{
    int a00[0x50];
};

struct Visit_1408C3DF0
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_1408C3DF0& tFirst, Second_1408C3DF0& tSecond) const;   // 0x00000001408CFED0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x00000001408C3DF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408C3DF0, Second_1408C3DF0>::each(Visit_1408C3DF0) const;
