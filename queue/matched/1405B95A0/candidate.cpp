// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1405B95A0
{
    unsigned long long aData[5];
};

using View_1405B95A0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1405B95A0>;

struct Registry_1405B95A0
{
    entt::storage_traits<entt::entity, Component_1405B95A0>::storage_type* Assure();   // 0x00000001405CAEC0

    View_1405B95A0 View() { return { *Assure() }; }
};

struct Entry_1405B95A0;

struct Loader_1405B95A0
{
    Registry_1405B95A0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1405B95A0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_1405B95A0
{
    Loader_1405B95A0* pLoader;                  // 0x00
    Entry_1405B95A0** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_1405B95A0& tComponent) const;   // 0x00000001405CC090
};

// 0x00000001405B95A0
void sub_00000001405B95A0(Loader_1405B95A0* pLoader)
{
    Entry_1405B95A0* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_1405B95A0{ pLoader, &pNext, &bFound });
}
