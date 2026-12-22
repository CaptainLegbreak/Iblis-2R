// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14082BC20
{
    unsigned long long aData[371];
};

using View_14082BC20 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14082BC20>;

struct Registry_14082BC20
{
    entt::storage_traits<entt::entity, Component_14082BC20>::storage_type* Assure();   // 0x000000014070F680

    View_14082BC20 View() { return { *Assure() }; }
};

struct Entry_14082BC20;

struct Loader_14082BC20
{
    Registry_14082BC20* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14082BC20* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_14082BC20
{
    Loader_14082BC20* pLoader;                  // 0x00
    Entry_14082BC20** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_14082BC20& tComponent) const;   // 0x0000000140837790
};

// 0x000000014082BC20
void sub_000000014082BC20(Loader_14082BC20* pLoader)
{
    Entry_14082BC20* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_14082BC20{ pLoader, &pNext, &bFound });
}
