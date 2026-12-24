// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1407BAAE0
{
    unsigned long long aData[371];
};

using View_1407BAAE0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1407BAAE0>;

struct Registry_1407BAAE0
{
    entt::storage_traits<entt::entity, Component_1407BAAE0>::storage_type* Assure();   // 0x000000014069F980

    View_1407BAAE0 View() { return { *Assure() }; }
};

struct Entry_1407BAAE0;

struct Loader_1407BAAE0
{
    Registry_1407BAAE0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1407BAAE0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_1407BAAE0
{
    Loader_1407BAAE0* pLoader;                  // 0x00
    Entry_1407BAAE0** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_1407BAAE0& tComponent) const;   // 0x00000001407C65D0
};

// 0x00000001407BAAE0
void sub_00000001407BAAE0(Loader_1407BAAE0* pLoader)
{
    Entry_1407BAAE0* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_1407BAAE0{ pLoader, &pNext, &bFound });
}
