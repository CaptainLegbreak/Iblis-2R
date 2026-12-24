// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140536DA0
{
    int a00[0x18];
};
struct Second_140536DA0
{
    int a00[0x34];
};

void sub_000000014052F120(void* pUnused, int nUnused, First_140536DA0& tFirst, Second_140536DA0& tSecond);   // 0x000000014052F120
struct Visit_140536DA0
{
    void operator()(First_140536DA0& tFirst, Second_140536DA0& tSecond) const
    {
        // non-original: the first two arguments are dropped at every call, so their values aren't known
        sub_000000014052F120(nullptr, 0, tFirst, tSecond);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140536DA0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140536DA0, Second_140536DA0>::each(Visit_140536DA0) const;
