// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1405B9430
{
    unsigned long long aData[12];
};

using View_1405B9430 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1405B9430>;

struct Registry_1405B9430
{
    entt::storage_traits<entt::entity, Component_1405B9430>::storage_type* Assure();   // 0x00000001405CA990

    View_1405B9430 View() { return { *Assure() }; }
};

struct Entry_1405B9430;

struct Loader_1405B9430
{
    Registry_1405B9430* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1405B9430* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_1405B9430
{
    Loader_1405B9430* pLoader;                  // 0x00
    Entry_1405B9430** ppNext;                   // 0x08
    Loader_1405B9430** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_1405B9430& tComponent) const;   // 0x00000001405CBED0
};

// 0x00000001405B9430
void sub_00000001405B9430(Loader_1405B9430* pLoader)
{
    Loader_1405B9430* pSelf = pLoader;
    Entry_1405B9430* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1405B9430{ pLoader, &pNext, &pSelf });
}
