// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1408A9940
{
    unsigned long long aData[61];
};

using View_1408A9940 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1408A9940>;

struct Registry_1408A9940
{
    entt::storage_traits<entt::entity, Component_1408A9940>::storage_type* Assure();   // 0x00000001405A88B0

    View_1408A9940 View() { return { *Assure() }; }
};

struct Entry_1408A9940;

struct Loader_1408A9940
{
    Registry_1408A9940* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1408A9940* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1408A9940
{
    Loader_1408A9940* pLoader;                  // 0x00
    Entry_1408A9940** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_1408A9940& tComponent) const;   // 0x00000001408C2CE0
};

// 0x00000001408A9940
void sub_00000001408A9940(Loader_1408A9940* pLoader)
{
    Entry_1408A9940* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1408A9940{ pLoader, &pNext });
}
