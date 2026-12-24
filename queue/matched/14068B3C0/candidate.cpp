// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14068B3C0
{
    alignas(8) char aData[0x20];

    Component_14068B3C0(const Component_14068B3C0& t);
};

struct Storage_14068B3C0;
// Adds the component to its pool for the entity.
void sub_000000014068C7C0(Storage_14068B3C0* pStorage, entt::entity nEntity, const Component_14068B3C0& tValue);   // 0x000000014068C7C0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068B3C0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068B3C0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068B3C0& tComponent)
    {
        sub_000000014068C7C0(this, nEntity, tComponent);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140523DF0;
struct Registry_140523DF0
{
    Pool_140523DF0& Assure();   // 0x0000000140523DF0
};

struct Entry_14068B3C0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068B3C0
{
    void* pUnk00;                           // 0x00
    Registry_140523DF0* pRegistry;          // 0x08
    Entry_14068B3C0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068B3C0* End() const { return pEntries + nEntries; }
};

struct Span_14068B3C0
{
    Entry_14068B3C0* pData;
    unsigned long long nSize;
    Entry_14068B3C0* begin() const { return pData; }
    Entry_14068B3C0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068B3C0* Circular(Entry_14068B3C0* pBegin, Entry_14068B3C0* pEnd, Entry_14068B3C0* pHint, int nKey, const Table_14068B3C0* pTable)
{
    Entry_14068B3C0* p = pHint;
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
            return pBegin + pTable->nEntries;
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_14068B3C0
{
    Table_14068B3C0* pTable;                // 0x00
    Entry_14068B3C0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14068B3C0& tComponent) const
    {
        Table_14068B3C0* p = pTable;
        const Span_14068B3C0& t = reinterpret_cast<const Span_14068B3C0&>(p->pEntries);
        Entry_14068B3C0* const pHint = *ppHint;
        Entry_14068B3C0* const pFirst = t.begin();
        Entry_14068B3C0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140523DF0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14068B3C0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014068B3C0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14068B3C0>::each<Visit_14068B3C0>(Visit_14068B3C0) const;
