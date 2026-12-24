// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component, and calls the functor.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405450E0 { int aData[4]; };
struct C1_140545240 { int aData[1]; };
struct C2_1405450E0 { int aData[3]; };
struct E3_140545240 {};

struct Visit_1405450E0;
// Arguments 1 and 3 are unused (LTCG drops the setup); what the caller passed there is not known.
void sub_00000001404FFD00(const Visit_1405450E0* pThis, void* pUnused1, const C0_1405450E0& t0, void* pUnused3, C2_1405450E0& t2);   // 0x00000001404FFD00

struct Visit_1405450E0
{
    void* pCapture;

    void operator()(entt::entity, const C0_1405450E0& t0, const C1_140545240&, const C2_1405450E0& t2) const
    {
        sub_00000001404FFD00(this, nullptr, t0, nullptr, (C2_1405450E0&)t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"


// 0x0000000140545240
template void entt::basic_view<entt::entity, entt::exclude_t<>, const C0_1405450E0, const C1_140545240, const C2_1405450E0, const E3_140545240>::traverse<const E3_140545240, Visit_1405450E0>(Visit_1405450E0) const;
