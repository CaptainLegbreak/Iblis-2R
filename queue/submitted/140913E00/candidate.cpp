// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140913E00
{
    int a00[3];
    int nCount;                                // 0x0C
    int a10[15];
};
struct Second_140913E00 {  };
struct Third_140913E00 { int n; };

// Sets each one's count back to zero.
struct Visit_140913E00
{
    void operator()(First_140913E00& tFirst, Third_140913E00&) const { tFirst.nCount = 0; }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140913E00
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140913E00, Second_140913E00, Third_140913E00>::each(Visit_140913E00) const;
