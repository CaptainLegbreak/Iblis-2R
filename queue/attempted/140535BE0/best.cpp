// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Event, Tag>::each: the smaller pool drives the visit of the entities
// that have both components and hands each event to the owner's visit.
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }

struct Event_140535BE0 { char aData[0xD0]; };
struct Tag_140535BE0 {};

struct Owner_14053ACD0
{
    void* ppRegistry;                       // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Event_14053ACD0;
void sub_000000014053ACD0(Owner_14053ACD0* pThis, void* pUnused, const Event_14053ACD0* pEvent);   // 0x000000014053ACD0

struct Visit_140535BE0 : Owner_14053ACD0
{
    void operator()(entt::entity nEntity, const Event_140535BE0& tEvent) const;
};

namespace std
{
inline void apply(Visit_140535BE0& tVisit, std::tuple<entt::entity, const Event_140535BE0&>&& tPack)
{
    sub_000000014053ACD0(&tVisit, (void*)(unsigned long long)std::get<0>(tPack), (const Event_14053ACD0*)&std::get<1>(tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140535BE0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Event_140535BE0, Tag_140535BE0>::each(Visit_140535BE0) const;
