// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14070B930
{
    int aData[11];
};

using View_14070B930 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14070B930>;

struct Registry_14070B930
{
    entt::storage_traits<entt::entity, Component_14070B930>::storage_type* Assure();   // 0x00000001406F6F60

    View_14070B930 View() { return { *Assure() }; }
};

struct Entry_14070B930;

struct Loader_14070B930
{
    Registry_14070B930* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14070B930* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_14070B930
{
    Loader_14070B930* pLoader;                  // 0x00
    Entry_14070B930** ppNext;                   // 0x08
    Loader_14070B930** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_14070B930& tComponent) const;   // 0x000000014070F000
};

// 0x000000014070B930
void sub_000000014070B930(Loader_14070B930* pLoader)
{
    Loader_14070B930* pSelf = pLoader;
    Entry_14070B930* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14070B930{ pLoader, &pNext, &pSelf });
}
