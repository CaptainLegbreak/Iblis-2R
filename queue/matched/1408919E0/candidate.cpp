// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1408919E0
{
    int aData[11];
};

using View_1408919E0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1408919E0>;

struct Registry_1408919E0
{
    entt::storage_traits<entt::entity, Component_1408919E0>::storage_type* Assure();   // 0x000000014084A260

    View_1408919E0 View() { return { *Assure() }; }
};

struct Entry_1408919E0;

struct Loader_1408919E0
{
    Registry_1408919E0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1408919E0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_1408919E0
{
    Loader_1408919E0* pLoader;                  // 0x00
    Entry_1408919E0** ppNext;                   // 0x08
    Loader_1408919E0** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_1408919E0& tComponent) const;   // 0x00000001408982E0
};

// 0x00000001408919E0
void sub_00000001408919E0(Loader_1408919E0* pLoader)
{
    Loader_1408919E0* pSelf = pLoader;
    Entry_1408919E0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1408919E0{ pLoader, &pNext, &pSelf });
}
