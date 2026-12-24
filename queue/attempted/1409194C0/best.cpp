// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1409194C0 { void* p; int a00[50]; };
struct Second_1409194C0 { float a00[34]; };
struct Third_1409194C0 { int n; };
struct Hidden_1409194C0 {};

struct Visit_1409194C0;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
__declspec(noalias) void sub_0000000140918910(const Visit_1409194C0* pThis, entt::entity nEntity, const First_1409194C0& tFirst, const Second_1409194C0& tSecond);   // 0x0000000140918910

struct Visit_1409194C0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10

    void operator()(entt::entity nEntity, const First_1409194C0& tFirst, const Second_1409194C0& tSecond, const Third_1409194C0&) const
    {
        const Second_1409194C0* const p = &tSecond;
        sub_0000000140918910(this, entt::entity(0), tFirst, tSecond);
        // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
        _ReadWriteBarrier();
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001409194C0
template void entt::basic_view<entt::entity, entt::exclude_t<Hidden_1409194C0>, const First_1409194C0, const Second_1409194C0, const Third_1409194C0>::each(Visit_1409194C0) const;
