// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Event, Tag>::each: the smaller pool drives the visit of the entities
// that have both components and hands each event to the owner's visit.
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }

struct Event_1404C7340 { char aData[0xD0]; };
struct Tag_1404C7340 {};

struct Owner_1404CC430
{
    void* ppRegistry;                       // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Event_1404CC430;
void sub_00000001404CC430(Owner_1404CC430* pThis, void* pUnused, const Event_1404CC430* pEvent);   // 0x00000001404CC430

struct Visit_1404C7340 : Owner_1404CC430
{
    void operator()(entt::entity nEntity, const Event_1404C7340& tEvent) const;
};

namespace std
{
inline void apply(Visit_1404C7340& tVisit, std::tuple<entt::entity, const Event_1404C7340&>&& tPack)
{
    sub_00000001404CC430(&tVisit, (void*)(unsigned long long)std::get<0>(tPack), (const Event_1404CC430*)&std::get<1>(tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001404C7340
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Event_1404C7340, Tag_1404C7340>::each(Visit_1404C7340) const;
