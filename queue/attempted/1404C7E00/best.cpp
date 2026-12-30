// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on as one pack. The visit has no captures.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct First_1404C7E00 { int aData[52]; };
struct Second_1404C7E00 { int aData[12]; };
struct Pack_1404C7E00;

struct Visit_1404C7E00;
// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals and fields alone.
__declspec(noalias) void sub_00000001404CD580(const Visit_1404C7E00* pUnused, const Pack_1404C7E00* pPack);   // 0x00000001404CD580

struct Visit_1404C7E00
{
    void operator()(entt::entity nEntity, First_1404C7E00& tFirst, Second_1404C7E00& tSecond) const;
};

namespace std
{
inline void apply(Visit_1404C7E00& tVisit, std::tuple<entt::entity, First_1404C7E00&, Second_1404C7E00&>&& tPack)
{
    // The visit has no captures; the original passes no pointer to it.
    sub_00000001404CD580(nullptr, reinterpret_cast<const Pack_1404C7E00*>(&tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001404C7E00
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1404C7E00, Second_1404C7E00>::each(Visit_1404C7E00) const;
