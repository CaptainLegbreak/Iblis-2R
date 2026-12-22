// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"
#include <tuple>

struct Component_14089A030
{
    unsigned long long aData[6];
};

using View_14089A030 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14089A030>;

struct Registry_14089A030
{
    entt::storage_traits<entt::entity, Component_14089A030>::storage_type* Assure();   // 0x000000014053BC10

    View_14089A030 View() { return { *Assure() }; }
};

struct Entry_14089A030;

struct Loader_14089A030
{
    Registry_14089A030* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14089A030* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visitor_14089A030
{
    Loader_14089A030* pLoader;                  // 0x00
    Entry_14089A030** ppNext;                   // 0x08

    void Visit(const std::tuple<entt::entity, Component_14089A030&>& tEach) const;   // 0x00000001408C2B60
};

// 0x000000014089A030
void sub_000000014089A030(Loader_14089A030* pLoader)
{
    Entry_14089A030* pNext = pLoader->pEntries;
    const Visitor_14089A030 tVisitor{ pLoader, &pNext };
    for (auto tEach : pLoader->pRegistry->View().each())
        tVisitor.Visit(tEach);
}
