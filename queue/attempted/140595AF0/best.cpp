// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140595AF0 { int a00[4]; };
struct Second_140595AF0 { int a00[1]; };
struct Third_140595AF0 { int a00[3]; };

struct Visit_140595AF0;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
__declspec(noalias) void sub_000000014056E8F0(const Visit_140595AF0* pThis, entt::entity nEntity, First_140595AF0& tFirst, const Second_140595AF0* pUnused3, Third_140595AF0& tThird);   // 0x000000014056E8F0

struct Visit_140595AF0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity& nEntity, First_140595AF0& tFirst, const Second_140595AF0& tSecond, Third_140595AF0& tThird) const
    {
        sub_000000014056E8F0(this, nEntity, tFirst, (const Second_140595AF0*)&tThird, tThird);
        // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
        _ReadWriteBarrier();
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140595AF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140595AF0, const Second_140595AF0, Third_140595AF0>::each(Visit_140595AF0) const;
