// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140596930
{
    char a00[0x2];
};
struct Second_140596930
{
    int a00[0x4];
};
struct Third_140596930
{
    int a00[0x34];
};

struct Visit_140596930
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140596930& tFirst, Second_140596930& tSecond, Third_140596930& tThird) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001405B5740(Visit_140596930& tVisit, std::tuple<entt::entity, First_140596930&, Second_140596930&, Third_140596930&>&& tPack);   // 0x00000001405B5740
namespace std
{
inline void apply(Visit_140596930& tVisit, std::tuple<entt::entity, First_140596930&, Second_140596930&, Third_140596930&>&& tPack)
{
    sub_00000001405B5740(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140596930
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140596930, Second_140596930, Third_140596930>::each(Visit_140596930) const;
