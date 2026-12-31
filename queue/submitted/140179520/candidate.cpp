// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every component of the pool.
// iblis: std:c++17
#include <tuple>
#include <intrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The count block of a shared object.
class Counts_140179520
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18

    void Release()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
                DeleteThis();
        }
    }

    long nUses;                    // 0x08
    long nWeaks;                   // 0x0C
};
struct Link_1400EE290
{
    void* pObject;                          // 0x00
    Counts_140179520* pCounts;              // 0x08
};
struct Component_140179520
{
    Link_1400EE290 tLink;                   // 0x00
    char pad010[0x100];
};
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

// Closes the link of a component and lets go of its object.
struct Visit_140179520
{
    __forceinline void operator()(const entt::entity nEntity, Component_140179520& tComponent) const
    {
        Link_1400EE290& tLink = tComponent.tLink;
        if (tLink.pObject)
        {
            sub_00000001405DC830(&tLink);
            Counts_140179520* pCounts = tLink.pCounts;
            tLink.pObject = nullptr;
            tLink.pCounts = nullptr;
            if (pCounts)
                pCounts->Release();
        }
    }
};

// non-original: std::apply for this visitor, only to have it inlined as the original has it.
namespace std
{
__forceinline void apply(Visit_140179520& tVisit, const tuple<const entt::entity&, Component_140179520&>& tPack)
{
    tVisit(get<0>(tPack), get<1>(tPack));
}
}

// 0x0000000140179520
template void entt::basic_view<entt::entity, entt::exclude_t<>, Component_140179520>::each<Visit_140179520>(Visit_140179520) const;
