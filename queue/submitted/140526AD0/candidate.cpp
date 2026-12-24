// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140526AD0
{
    int a00[0x34];
};
struct Second_140526AD0
{
    int a00[0xc];
};

struct Visit_140526AD0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140526AD0& tFirst, Second_140526AD0& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001405409F0(Visit_140526AD0& tVisit, std::tuple<entt::entity, First_140526AD0&, Second_140526AD0&>&& tPack);   // 0x00000001405409F0
namespace std
{
inline void apply(Visit_140526AD0& tVisit, std::tuple<entt::entity, First_140526AD0&, Second_140526AD0&>&& tPack)
{
    sub_00000001405409F0(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140526AD0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140526AD0, Second_140526AD0>::each(Visit_140526AD0) const;
