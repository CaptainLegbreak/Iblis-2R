// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1405888E0
{
    unsigned long long aData[13];
};

using View_1405888E0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1405888E0>;

struct Registry_1405888E0
{
    entt::storage_traits<entt::entity, Component_1405888E0>::storage_type* Assure();   // 0x00000001405A4C70

    View_1405888E0 View() { return { *Assure() }; }
};

struct Entry_1405888E0;

struct Loader_1405888E0
{
    Registry_1405888E0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1405888E0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1405888E0
{
    Loader_1405888E0* pLoader;                  // 0x00
    Entry_1405888E0** ppNext;                   // 0x08

    // noalias (non-original): link-time code generation knew that the visit keeps no pointer to its arguments.
    __declspec(noalias) void operator()(const entt::entity& entity, Component_1405888E0& tComponent) const;   // 0x00000001405C18C0
};

// 0x00000001405888E0
void sub_00000001405888E0(Loader_1405888E0* pLoader)
{
    Entry_1405888E0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1405888E0{ pLoader, &pNext });
}
