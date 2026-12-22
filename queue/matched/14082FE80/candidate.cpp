// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14082FE80
{
    unsigned long long aData[12];
};

using View_14082FE80 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14082FE80>;

struct Registry_14082FE80
{
    entt::storage_traits<entt::entity, Component_14082FE80>::storage_type* Assure();   // 0x000000014058DDA0

    View_14082FE80 View() { return { *Assure() }; }
};

struct Entry_14082FE80;

struct Loader_14082FE80
{
    Registry_14082FE80* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14082FE80* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_14082FE80
{
    Loader_14082FE80* pLoader;                  // 0x00
    Entry_14082FE80** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_14082FE80& tComponent) const;   // 0x0000000140839390
};

// 0x000000014082FE80
void sub_000000014082FE80(Loader_14082FE80* pLoader)
{
    Entry_14082FE80* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14082FE80{ pLoader, &pNext });
}
