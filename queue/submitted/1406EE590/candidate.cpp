// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1406EE590
{
    unsigned long long aData[12];
};

using View_1406EE590 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1406EE590>;

struct Registry_1406EE590
{
    entt::storage_traits<entt::entity, Component_1406EE590>::storage_type* Assure();   // 0x0000000140580220

    View_1406EE590 View() { return { *Assure() }; }
};

struct Entry_1406EE590;

struct Loader_1406EE590
{
    Registry_1406EE590* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1406EE590* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1406EE590
{
    Loader_1406EE590* pLoader;                  // 0x00
    Entry_1406EE590** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_1406EE590& tComponent) const;   // 0x00000001406F9C50
};

// 0x00000001406EE590
void sub_00000001406EE590(Loader_1406EE590* pLoader)
{
    Entry_1406EE590* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1406EE590{ pLoader, &pNext });
}
