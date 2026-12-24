// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1405271C0 { int a00[4]; };
struct Second_1405271C0 { int a00[1]; };
struct Third_1405271C0 { int a00[3]; };

struct Visit_1405271C0;
// noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
__declspec(noalias) void sub_00000001404FFF40(const Visit_1405271C0* pThis, entt::entity nEntity, First_1405271C0& tFirst, const Second_1405271C0* pUnused3, Third_1405271C0& tThird);   // 0x00000001404FFF40

struct Visit_1405271C0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity& nEntity, First_1405271C0& tFirst, const Second_1405271C0& tSecond, Third_1405271C0& tThird) const
    {
        sub_00000001404FFF40(this, nEntity, tFirst, (const Second_1405271C0*)&tThird, tThird);
        // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
        _ReadWriteBarrier();
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001405271C0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1405271C0, const Second_1405271C0, Third_1405271C0>::each(Visit_1405271C0) const;
