// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140519ED0
{
    unsigned long long aData[13];
};

using View_140519ED0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140519ED0>;

struct Registry_140519ED0
{
    entt::storage_traits<entt::entity, Component_140519ED0>::storage_type* Assure();   // 0x0000000140536340

    View_140519ED0 View() { return { *Assure() }; }
};

struct Entry_140519ED0;

struct Loader_140519ED0
{
    Registry_140519ED0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140519ED0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_140519ED0
{
    Loader_140519ED0* pLoader;                  // 0x00
    Entry_140519ED0** ppNext;                   // 0x08

    // noalias (non-original): link-time code generation knew that the visit keeps no pointer to its arguments.
    __declspec(noalias) void operator()(const entt::entity& entity, Component_140519ED0& tComponent) const;   // 0x0000000140552DB0
};

// 0x0000000140519ED0
void sub_0000000140519ED0(Loader_140519ED0* pLoader)
{
    Entry_140519ED0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140519ED0{ pLoader, &pNext });
}
