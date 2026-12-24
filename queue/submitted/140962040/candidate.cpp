// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140962040
{
    int a00[0x18];
};
struct Second_140962040
{
    int a00[0x34];
};
struct Third_140962040 {};

struct Visit_140962040
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10
    void* p18;                                 // 0x18

    void operator()(First_140962040& tFirst, Second_140962040& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140963830(Visit_140962040& tVisit, std::tuple<First_140962040&, Second_140962040&>&& tPack);   // 0x0000000140963830
namespace std
{
inline void apply(Visit_140962040& tVisit, std::tuple<First_140962040&, Second_140962040&>&& tPack)
{
    sub_0000000140963830(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140962040
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140962040, Second_140962040, Third_140962040>::each(Visit_140962040) const;
