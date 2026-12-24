// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891870
{
    int aData[9];
};

using View_140891870 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891870>;

struct Registry_140891870
{
    entt::storage_traits<entt::entity, Component_140891870>::storage_type* Assure();   // 0x0000000140849E60

    View_140891870 View() { return { *Assure() }; }
};

struct Entry_140891870;

struct Loader_140891870
{
    Registry_140891870* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891870* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140891870
{
    Loader_140891870* pLoader;                  // 0x00
    Entry_140891870** ppNext;                   // 0x08
    Loader_140891870** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140891870& tComponent) const;   // 0x0000000140898180
};

// 0x0000000140891870
void sub_0000000140891870(Loader_140891870* pLoader)
{
    Loader_140891870* pSelf = pLoader;
    Entry_140891870* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140891870{ pLoader, &pNext, &pSelf });
}
