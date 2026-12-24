// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408A27E0
{
    int a00[3];
    int nCount;                                // 0x0C
    int a10[15];
};
struct Second_1408A27E0 {  };
struct Third_1408A27E0 { int n; };

// Sets each one's count back to zero.
struct Visit_1408A27E0
{
    void operator()(First_1408A27E0& tFirst, Third_1408A27E0&) const { tFirst.nCount = 0; }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001408A27E0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408A27E0, Second_1408A27E0, Third_1408A27E0>::each(Visit_1408A27E0) const;
