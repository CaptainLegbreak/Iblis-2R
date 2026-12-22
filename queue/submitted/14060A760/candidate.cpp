// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14060A760
{
    unsigned long long aData[214];
};

using View_14060A760 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14060A760>;

struct Registry_14060A760
{
    entt::storage_traits<entt::entity, Component_14060A760>::storage_type* Assure();   // 0x00000001405A58B0

    View_14060A760 View() { return { *Assure() }; }
};

struct Entry_14060A760;

struct Loader_14060A760
{
    Registry_14060A760* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14060A760* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_14060A760
{
    Loader_14060A760* pLoader;                  // 0x00
    Entry_14060A760** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_14060A760& tComponent) const;   // 0x000000014060B8C0
};

// 0x000000014060A760
void sub_000000014060A760(Loader_14060A760* pLoader)
{
    Entry_14060A760* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14060A760{ pLoader, &pNext });
}
