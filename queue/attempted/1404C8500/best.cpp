// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1404C8500
{
    int a00[0x18];
};
struct Second_1404C8500
{
    int a00[0x34];
};

void sub_00000001404C0880(void* pUnused, int nUnused, First_1404C8500& tFirst, Second_1404C8500& tSecond);   // 0x00000001404C0880
struct Visit_1404C8500
{
    void operator()(First_1404C8500& tFirst, Second_1404C8500& tSecond) const
    {
        // non-original: the first two arguments are dropped at every call, so their values aren't known
        sub_00000001404C0880(nullptr, 0, tFirst, tSecond);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x00000001404C8500
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1404C8500, Second_1404C8500>::each(Visit_1404C8500) const;
