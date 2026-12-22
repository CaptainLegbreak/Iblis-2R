// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1409034F0
{
    unsigned long long aData[41];
};

using View_1409034F0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1409034F0>;

struct Registry_1409034F0
{
    entt::storage_traits<entt::entity, Component_1409034F0>::storage_type* Assure();   // 0x00000001408B8F50

    View_1409034F0 View() { return { *Assure() }; }
};

struct Entry_1409034F0;

struct Loader_1409034F0
{
    Registry_1409034F0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1409034F0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_1409034F0
{
    Loader_1409034F0* pLoader;                  // 0x00
    Entry_1409034F0** ppNext;                   // 0x08
    Loader_1409034F0** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_1409034F0& tComponent) const;   // 0x0000000140909B10
};

// 0x00000001409034F0
void sub_00000001409034F0(Loader_1409034F0* pLoader)
{
    Loader_1409034F0* pSelf = pLoader;
    Entry_1409034F0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1409034F0{ pLoader, &pNext, &pSelf });
}
