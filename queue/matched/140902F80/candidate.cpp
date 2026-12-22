// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902F80
{
    int aData[11];
};

using View_140902F80 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902F80>;

struct Registry_140902F80
{
    entt::storage_traits<entt::entity, Component_140902F80>::storage_type* Assure();   // 0x00000001408BB760

    View_140902F80 View() { return { *Assure() }; }
};

struct Entry_140902F80;

struct Loader_140902F80
{
    Registry_140902F80* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902F80* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140902F80
{
    Loader_140902F80* pLoader;                  // 0x00
    Entry_140902F80** ppNext;                   // 0x08
    Loader_140902F80** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140902F80& tComponent) const;   // 0x0000000140909900
};

// 0x0000000140902F80
void sub_0000000140902F80(Loader_140902F80* pLoader)
{
    Loader_140902F80* pSelf = pLoader;
    Entry_140902F80* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140902F80{ pLoader, &pNext, &pSelf });
}
