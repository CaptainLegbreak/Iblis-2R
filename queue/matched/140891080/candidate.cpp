// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891080
{
    unsigned long long aData[74];
};

using View_140891080 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891080>;

struct Registry_140891080
{
    entt::storage_traits<entt::entity, Component_140891080>::storage_type* Assure();   // 0x0000000140848160

    View_140891080 View() { return { *Assure() }; }
};

struct Entry_140891080;

struct Loader_140891080
{
    Registry_140891080* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891080* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140891080
{
    Loader_140891080* pLoader;                  // 0x00
    Entry_140891080** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140891080& tComponent) const;   // 0x00000001408970A0
};

// 0x0000000140891080
void sub_0000000140891080(Loader_140891080* pLoader)
{
    Entry_140891080* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140891080{ pLoader, &pNext, &bFound });
}
