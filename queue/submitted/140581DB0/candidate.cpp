// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140581DB0
{
    unsigned long long aData[14];
};

using View_140581DB0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140581DB0>;

struct Registry_140581DB0
{
    entt::storage_traits<entt::entity, Component_140581DB0>::storage_type* Assure();   // 0x000000014058F110

    View_140581DB0 View() { return { *Assure() }; }
};

struct Entry_140581DB0;

struct Loader_140581DB0
{
    Registry_140581DB0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140581DB0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_140581DB0
{
    Loader_140581DB0* pLoader;                  // 0x00
    Entry_140581DB0** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_140581DB0& tComponent) const;   // 0x00000001405BCF90
};

// 0x0000000140581DB0
void sub_0000000140581DB0(Loader_140581DB0* pLoader)
{
    Entry_140581DB0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140581DB0{ pLoader, &pNext });
}
