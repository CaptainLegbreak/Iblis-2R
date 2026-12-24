// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14069BC60
{
    int aData[11];
};

using View_14069BC60 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14069BC60>;

struct Registry_14069BC60
{
    entt::storage_traits<entt::entity, Component_14069BC60>::storage_type* Assure();   // 0x0000000140687330

    View_14069BC60 View() { return { *Assure() }; }
};

struct Entry_14069BC60;

struct Loader_14069BC60
{
    Registry_14069BC60* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14069BC60* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_14069BC60
{
    Loader_14069BC60* pLoader;                  // 0x00
    Entry_14069BC60** ppNext;                   // 0x08
    Loader_14069BC60** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_14069BC60& tComponent) const;   // 0x000000014069F300
};

// 0x000000014069BC60
void sub_000000014069BC60(Loader_14069BC60* pLoader)
{
    Loader_14069BC60* pSelf = pLoader;
    Entry_14069BC60* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14069BC60{ pLoader, &pNext, &pSelf });
}
