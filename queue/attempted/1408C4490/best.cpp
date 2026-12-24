// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408C4490
{
    int a00[0x18];
};
struct Second_1408C4490
{
    int a00[0x6];
};

struct Visit_1408C4490
{
    void* p00;                                 // 0x00

    void operator()(First_1408C4490& tFirst, Second_1408C4490& tSecond) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond);
    }
    void Visit(int nUnused, First_1408C4490& tFirst, Second_1408C4490& tSecond) const;   // 0x00000001408BD0C0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x00000001408C4490
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408C4490, Second_1408C4490>::each(Visit_1408C4490) const;
