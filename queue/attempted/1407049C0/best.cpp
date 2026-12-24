// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

struct First_1407049C0 { char a00[0x2C]; };
struct Second_1407049C0 { char a00[0x60]; };

struct Visit_1407049C0
{
    void* p00;                                 // 0x00

    void operator()(First_1407049C0& tFirst, Second_1407049C0& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_0000000140705BC0(Visit_1407049C0& tVisit, std::tuple<First_1407049C0&, Second_1407049C0&>&& tPack);   // 0x0000000140705BC0
namespace std
{
inline void apply(Visit_1407049C0& tVisit, std::tuple<First_1407049C0&, Second_1407049C0&>&& tPack)
{
    sub_0000000140705BC0(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x00000001407049C0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1407049C0, Second_1407049C0>::each(Visit_1407049C0) const;
