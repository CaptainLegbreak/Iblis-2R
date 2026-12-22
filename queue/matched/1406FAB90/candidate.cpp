// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <new>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The component's own move; it stands in a class of its own so that the copy can be named too.
struct Moved_1406FAB90
{
    Moved_1406FAB90(Moved_1406FAB90&& t);   // 0x00000001401B01C0
};

struct Component_1406FAB90
{
    alignas(8) char aData[0x110];

    Component_1406FAB90(const Component_1406FAB90& t);   // 0x00000001406FC850
    __forceinline Component_1406FAB90(Component_1406FAB90&& t) { new (this) Moved_1406FAB90(reinterpret_cast<Moved_1406FAB90&&>(t)); }
    Component_1406FAB90& operator=(Component_1406FAB90&& t);
    ~Component_1406FAB90();   // 0x00000001401B0260
};

template<> template<> Component_1406FAB90* std::vector<Component_1406FAB90>::_Emplace_reallocate<Component_1406FAB90>(Component_1406FAB90* const pWhere, Component_1406FAB90&& tValue);   // 0x00000001406FE9D0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FAB90 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FAB90> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FAB90& tComponent)
    {
        tInstances.push_back(Component_1406FAB90(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1401B15C0;
struct Registry_1401B15C0
{
    Pool_1401B15C0& Assure();   // 0x00000001401B15C0
};

struct Entry_1406FAB90
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FAB90
{
    void* pUnk00;                           // 0x00
    Registry_1401B15C0* pRegistry;          // 0x08
    Entry_1406FAB90* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FAB90* End() const { return pEntries + nEntries; }
};

struct Span_1406FAB90
{
    Entry_1406FAB90* pData;
    unsigned long long nSize;
    Entry_1406FAB90* begin() const { return pData; }
    Entry_1406FAB90* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FAB90* Circular(Entry_1406FAB90* pBegin, Entry_1406FAB90* pEnd, Entry_1406FAB90* pHint, int nKey, const Table_1406FAB90* pTable)
{
    Entry_1406FAB90* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_1406FAB90
{
    Table_1406FAB90* pTable;                // 0x00
    Entry_1406FAB90** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1406FAB90& tComponent) const
    {
        Table_1406FAB90* p = pTable;
        const Span_1406FAB90& t = reinterpret_cast<const Span_1406FAB90&>(p->pEntries);
        Entry_1406FAB90* const pHint = *ppHint;
        Entry_1406FAB90* const pFirst = t.begin();
        Entry_1406FAB90* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1401B15C0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1406FAB90&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001406FAB90
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1406FAB90>::each<Visit_1406FAB90>(Visit_1406FAB90) const;
