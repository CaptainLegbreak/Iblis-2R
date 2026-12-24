// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1409359D0
{
    int a00[0x34];
};
struct Second_1409359D0
{
    int a00[0xc];
};
struct Third_1409359D0
{
    int a00[0x1c];
};

struct Visit_1409359D0
{
    void* p00;                                 // 0x00

    void operator()(First_1409359D0& tFirst, Second_1409359D0& tSecond, Third_1409359D0& tThird) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond, tThird);
    }
    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void Visit(int nUnused, First_1409359D0& tFirst, Second_1409359D0& tSecond, Third_1409359D0& tThird) const;   // 0x0000000140941BC0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001409359D0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1409359D0, Second_1409359D0, Third_1409359D0>::each(Visit_1409359D0) const;
