// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902790
{
    unsigned long long aData[90];
};

using View_140902790 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902790>;

struct Registry_140902790
{
    entt::storage_traits<entt::entity, Component_140902790>::storage_type* Assure();   // 0x00000001408B9B30

    View_140902790 View() { return { *Assure() }; }
};

struct Entry_140902790;

struct Loader_140902790
{
    Registry_140902790* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902790* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140902790
{
    Loader_140902790* pLoader;                  // 0x00
    Entry_140902790** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140902790& tComponent) const;   // 0x0000000140908A10
};

// 0x0000000140902790
void sub_0000000140902790(Loader_140902790* pLoader)
{
    Entry_140902790* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140902790{ pLoader, &pNext, &bFound });
}
