// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140544500 { int aData[202]; };
struct C1_140544500 { int aData[148]; };
struct C2_140544500 { int aData[52]; };
struct C3_140544500 { int aData[24]; };
struct C4_140544500 { int aData[4]; };

// Arguments 0 and 1 are unused (LTCG drops the setup); what the caller passed there is not known.
void sub_00000001404FF6B0(void* pUnused0, void* pUnused1, C0_140544500& t0, const C1_140544500& t1, const C2_140544500& t2, const C3_140544500& t3, const C4_140544500& t4);   // 0x00000001404FF6B0

struct Visit_1405449C0
{
    void* aCaptures[8];

    void operator()(entt::entity, const C0_140544500& t0, const C1_140544500& t1, C2_140544500& t2, const C3_140544500& t3, const C4_140544500& t4) const
    {
        sub_00000001404FF6B0((void*)&t4, nullptr, (C0_140544500&)t0, t1, (const C2_140544500&)t2, t3, t4);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct X0_1405449C0 { int nUnused; };

// 0x00000001405449C0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405449C0>, const C0_140544500, const C1_140544500, C2_140544500, const C3_140544500, const C4_140544500>::traverse<C2_140544500, Visit_1405449C0>(Visit_1405449C0) const;
