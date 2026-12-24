// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14098C060 { void* p; int a00[50]; };
struct Second_14098C060 { float a00[34]; };
struct Third_14098C060 { int n; };
struct Hidden_14098C060 {};

struct Visit_14098C060;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
__declspec(noalias) void sub_000000014098B4B0(const Visit_14098C060* pThis, entt::entity nEntity, const First_14098C060& tFirst, const Second_14098C060& tSecond);   // 0x000000014098B4B0

struct Visit_14098C060
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10

    void operator()(entt::entity nEntity, const First_14098C060& tFirst, const Second_14098C060& tSecond, const Third_14098C060&) const
    {
        const Second_14098C060* const p = &tSecond;
        sub_000000014098B4B0(this, entt::entity(0), tFirst, tSecond);
        // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
        _ReadWriteBarrier();
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x000000014098C060
template void entt::basic_view<entt::entity, entt::exclude_t<Hidden_14098C060>, const First_14098C060, const Second_14098C060, const Third_14098C060>::each(Visit_14098C060) const;
