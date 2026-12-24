// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408C4160
{
    int a00[0x34];
};
struct Second_1408C4160
{
    int a00[0xc];
};
struct Third_1408C4160
{
    int a00[0x1c];
};

struct Visit_1408C4160
{
    void* p00;                                 // 0x00

    void operator()(First_1408C4160& tFirst, Second_1408C4160& tSecond, Third_1408C4160& tThird) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond, tThird);
    }
    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void Visit(int nUnused, First_1408C4160& tFirst, Second_1408C4160& tSecond, Third_1408C4160& tThird) const;   // 0x00000001408D0290
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001408C4160
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408C4160, Second_1408C4160, Third_1408C4160>::each(Visit_1408C4160) const;
