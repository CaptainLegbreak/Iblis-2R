// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
// iblis: std:c++17
#include <tuple>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// A component that points at another entity.
struct Follow_140525D10
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    entt::entity nTarget;                   // 0x08
};

void sub_00000001404F9610(void* pRegistry, unsigned int nEntity);   // 0x00000001404F9610

// Takes the target out when that entity is gone, and marks the one that pointed at it.
struct Visit_140525D10
{
    entt::registry*& pRegistry;             // 0x00

    __forceinline void operator()(const entt::entity nEntity, Follow_140525D10& tFollow) const
    {
        if (!pRegistry->valid(tFollow.nTarget))
        {
            tFollow.nTarget = entt::null;
            sub_00000001404F9610(pRegistry, static_cast<unsigned int>(nEntity));
        }
    }
};

// non-original: std::apply for this visitor, only to have it inlined as the original has it.
namespace std
{
__forceinline void apply(Visit_140525D10& tVisit, const tuple<const entt::entity&, Follow_140525D10&>& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

// 0x0000000140525D10
template void entt::basic_view<entt::entity, entt::exclude_t<>, Follow_140525D10>::each<Visit_140525D10>(Visit_140525D10) const;
