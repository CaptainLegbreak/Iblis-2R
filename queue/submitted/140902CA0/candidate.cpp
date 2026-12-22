// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902CA0
{
    unsigned long long aData[5];
};

using View_140902CA0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902CA0>;

struct Registry_140902CA0
{
    entt::storage_traits<entt::entity, Component_140902CA0>::storage_type* Assure();   // 0x00000001408BAEF0

    View_140902CA0 View() { return { *Assure() }; }
};

struct Entry_140902CA0;

struct Loader_140902CA0
{
    Registry_140902CA0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902CA0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140902CA0
{
    Loader_140902CA0* pLoader;                  // 0x00
    Entry_140902CA0** ppNext;                   // 0x08
    Loader_140902CA0** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140902CA0& tComponent) const;   // 0x0000000140909510
};

// 0x0000000140902CA0
void sub_0000000140902CA0(Loader_140902CA0* pLoader)
{
    Loader_140902CA0* pSelf = pLoader;
    Entry_140902CA0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140902CA0{ pLoader, &pNext, &pSelf });
}
