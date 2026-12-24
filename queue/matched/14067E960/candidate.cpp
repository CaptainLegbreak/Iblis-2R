// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14067E960
{
    unsigned long long aData[12];
};

using View_14067E960 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14067E960>;

struct Registry_14067E960
{
    entt::storage_traits<entt::entity, Component_14067E960>::storage_type* Assure();   // 0x0000000140511810

    View_14067E960 View() { return { *Assure() }; }
};

struct Entry_14067E960;

struct Loader_14067E960
{
    Registry_14067E960* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14067E960* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_14067E960
{
    Loader_14067E960* pLoader;                  // 0x00
    Entry_14067E960** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_14067E960& tComponent) const;   // 0x000000014068A020
};

// 0x000000014067E960
void sub_000000014067E960(Loader_14067E960* pLoader)
{
    Entry_14067E960* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14067E960{ pLoader, &pNext });
}
