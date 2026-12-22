// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140902620
{
    unsigned long long aData[74];
};

using View_140902620 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140902620>;

struct Registry_140902620
{
    entt::storage_traits<entt::entity, Component_140902620>::storage_type* Assure();   // 0x00000001408B9660

    View_140902620 View() { return { *Assure() }; }
};

struct Entry_140902620;

struct Loader_140902620
{
    Registry_140902620* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140902620* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140902620
{
    Loader_140902620* pLoader;                  // 0x00
    Entry_140902620** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140902620& tComponent) const;   // 0x00000001409086C0
};

// 0x0000000140902620
void sub_0000000140902620(Loader_140902620* pLoader)
{
    Entry_140902620* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140902620{ pLoader, &pNext, &bFound });
}
