// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408D2C50
{
    int a00[0x38];
};
struct Second_1408D2C50
{
    int a00[0x34];
};

struct Visit_1408D2C50
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const First_1408D2C50& tFirst, const Second_1408D2C50& tSecond) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond);
    }
    __declspec(noalias) void Visit(int nUnused, const First_1408D2C50& tFirst, const Second_1408D2C50& tSecond) const;   // 0x00000001408D3830
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x00000001408D2C50
template void entt::basic_view<entt::entity, entt::exclude_t<>, const First_1408D2C50, const Second_1408D2C50>::each(Visit_1408D2C50) const;
