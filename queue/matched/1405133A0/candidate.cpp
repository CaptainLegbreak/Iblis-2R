// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1405133A0
{
    unsigned long long aData[14];
};

using View_1405133A0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1405133A0>;

struct Registry_1405133A0
{
    entt::storage_traits<entt::entity, Component_1405133A0>::storage_type* Assure();   // 0x0000000140520740

    View_1405133A0 View() { return { *Assure() }; }
};

struct Entry_1405133A0;

struct Loader_1405133A0
{
    Registry_1405133A0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1405133A0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1405133A0
{
    Loader_1405133A0* pLoader;                  // 0x00
    Entry_1405133A0** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_1405133A0& tComponent) const;   // 0x000000014054E4C0
};

// 0x00000001405133A0
void sub_00000001405133A0(Loader_1405133A0* pLoader)
{
    Entry_1405133A0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1405133A0{ pLoader, &pNext });
}
