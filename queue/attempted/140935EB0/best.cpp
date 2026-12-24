// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140935EB0
{
    int a00[0xc];
};
struct Second_140935EB0
{
    int a00[0x6];
};
struct Third_140935EB0
{
    int a00[0x34];
};

struct Visit_140935EB0
{
    void* p00;                                 // 0x00

    void operator()(First_140935EB0& tFirst, Second_140935EB0& tSecond, Third_140935EB0& tThird) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond, tThird);
    }
    void Visit(int nUnused, First_140935EB0& tFirst, Second_140935EB0& tSecond, Third_140935EB0& tThird) const;   // 0x000000014092EBF0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140935EB0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140935EB0, Second_140935EB0, Third_140935EB0>::each(Visit_140935EB0) const;
