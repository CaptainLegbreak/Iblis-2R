// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140935D00
{
    int a00[0x18];
};
struct Second_140935D00
{
    int a00[0x6];
};

struct Visit_140935D00
{
    void* p00;                                 // 0x00

    void operator()(First_140935D00& tFirst, Second_140935D00& tSecond) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond);
    }
    void Visit(int nUnused, First_140935D00& tFirst, Second_140935D00& tSecond) const;   // 0x000000014092E810
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140935D00
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140935D00, Second_140935D00>::each(Visit_140935D00) const;
