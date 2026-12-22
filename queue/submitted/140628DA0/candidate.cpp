// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140628DA0
{
    unsigned long long aData[12];
};

using View_140628DA0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140628DA0>;

struct Registry_140628DA0
{
    entt::storage_traits<entt::entity, Component_140628DA0>::storage_type* Assure();   // 0x000000014063A300

    View_140628DA0 View() { return { *Assure() }; }
};

struct Entry_140628DA0;

struct Loader_140628DA0
{
    Registry_140628DA0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140628DA0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140628DA0
{
    Loader_140628DA0* pLoader;                  // 0x00
    Entry_140628DA0** ppNext;                   // 0x08
    Loader_140628DA0** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140628DA0& tComponent) const;   // 0x000000014063B840
};

// 0x0000000140628DA0
void sub_0000000140628DA0(Loader_140628DA0* pLoader)
{
    Loader_140628DA0* pSelf = pLoader;
    Entry_140628DA0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140628DA0{ pLoader, &pNext, &pSelf });
}
