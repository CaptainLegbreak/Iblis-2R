// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1406FA800
{
    alignas(8) char aData[0x80];

    Component_1406FA800(const Component_1406FA800& t);
};

struct Storage_1406FA800;
// Adds the component to its pool for the entity, and tells who listens.
Component_1406FA800& sub_00000001406FA9E0(Storage_1406FA800* pStorage, entt::registry& tRegistry, entt::entity nEntity, const Component_1406FA800& tValue);   // 0x00000001406FA9E0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FA800 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FA800> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FA800& tComponent)
    {
        sub_00000001406FA9E0(this, tRegistry, nEntity, tComponent);
    }
};

struct Pool_1401B1320;
struct Registry_1401B1320
{
    Pool_1401B1320& Assure();   // 0x00000001401B1320
};

struct Entry_1406FA800
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FA800
{
    void* pUnk00;                           // 0x00
    Registry_1401B1320* pRegistry;          // 0x08
    Entry_1406FA800* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FA800* End() const { return pEntries + nEntries; }
};

struct Span_1406FA800
{
    Entry_1406FA800* pData;
    unsigned long long nSize;
    Entry_1406FA800* begin() const { return pData; }
    Entry_1406FA800* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FA800* Circular(Entry_1406FA800* pBegin, Entry_1406FA800* pEnd, Entry_1406FA800* pHint, int nKey, const Table_1406FA800* pTable)
{
    Entry_1406FA800* p = pHint;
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
struct Visit_1406FA800
{
    Table_1406FA800* pTable;                // 0x00
    Entry_1406FA800** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1406FA800& tComponent) const
    {
        Table_1406FA800* p = pTable;
        const Span_1406FA800& t = reinterpret_cast<const Span_1406FA800&>(p->pEntries);
        Entry_1406FA800* const pHint = *ppHint;
        Entry_1406FA800* const pFirst = t.begin();
        Entry_1406FA800* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1401B1320* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1406FA800&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001406FA800
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1406FA800>::each<Visit_1406FA800>(Visit_1406FA800) const;
