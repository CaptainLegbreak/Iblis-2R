// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902AC0
{
    unsigned long long aData[23];
};

using View_140902AC0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902AC0>;

struct Registry_140902AC0
{
    entt::storage_traits<entt::entity, Component_140902AC0>::storage_type* Assure();   // 0x00000001408BA650

    View_140902AC0 View() { return { *Assure() }; }
};

struct Entry_140902AC0;

struct Loader_140902AC0
{
    Registry_140902AC0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902AC0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140902AC0
{
    Loader_140902AC0* pLoader;                  // 0x00
    Entry_140902AC0** ppNext;                   // 0x08
    Loader_140902AC0** ppSelf;                       // 0x10

    // noalias (non-original): link-time code generation knew that the visit keeps no pointer to its arguments.
    __declspec(noalias) void operator()(const entt::entity& entity, Component_140902AC0& tComponent) const;   // 0x000000014090A460
};

// 0x0000000140902AC0
void sub_0000000140902AC0(Loader_140902AC0* pLoader)
{
    Loader_140902AC0* pSelf = pLoader;
    Entry_140902AC0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140902AC0{ pLoader, &pNext, &pSelf });
}
