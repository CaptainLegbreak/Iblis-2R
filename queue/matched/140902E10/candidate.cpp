// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902E10
{
    int aData[9];
};

using View_140902E10 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902E10>;

struct Registry_140902E10
{
    entt::storage_traits<entt::entity, Component_140902E10>::storage_type* Assure();   // 0x00000001408BB360

    View_140902E10 View() { return { *Assure() }; }
};

struct Entry_140902E10;

struct Loader_140902E10
{
    Registry_140902E10* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902E10* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140902E10
{
    Loader_140902E10* pLoader;                  // 0x00
    Entry_140902E10** ppNext;                   // 0x08
    Loader_140902E10** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140902E10& tComponent) const;   // 0x00000001409097A0
};

// 0x0000000140902E10
void sub_0000000140902E10(Loader_140902E10* pLoader)
{
    Loader_140902E10* pSelf = pLoader;
    Entry_140902E10* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140902E10{ pLoader, &pNext, &pSelf });
}
