// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891360
{
    unsigned long long aData[46];
};

using View_140891360 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891360>;

struct Registry_140891360
{
    entt::storage_traits<entt::entity, Component_140891360>::storage_type* Assure();   // 0x0000000140848A00

    View_140891360 View() { return { *Assure() }; }
};

struct Entry_140891360;

struct Loader_140891360
{
    Registry_140891360* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891360* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140891360
{
    Loader_140891360* pLoader;                  // 0x00
    Entry_140891360** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140891360& tComponent) const;   // 0x0000000140897780
};

// 0x0000000140891360
void sub_0000000140891360(Loader_140891360* pLoader)
{
    Entry_140891360* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140891360{ pLoader, &pNext, &bFound });
}
