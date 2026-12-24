// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14068A610
{
    alignas(8) char aData[0x8];

    Component_14068A610(const Component_14068A610& t);
};

struct Storage_14068A610;
// Adds the component to its pool for the entity, and tells who listens.
Component_14068A610& sub_000000014068A800(Storage_14068A610* pStorage, entt::registry& tRegistry, entt::entity nEntity, const Component_14068A610& tValue);   // 0x000000014068A800

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068A610 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068A610> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068A610& tComponent)
    {
        sub_000000014068A800(this, tRegistry, nEntity, tComponent);
    }
};

struct Pool_140527DF0;
struct Registry_140527DF0
{
    Pool_140527DF0& Assure();   // 0x0000000140527DF0
};

struct Entry_14068A610
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068A610
{
    void* pUnk00;                           // 0x00
    Registry_140527DF0* pRegistry;          // 0x08
    Entry_14068A610* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068A610* End() const { return pEntries + nEntries; }
};

struct Span_14068A610
{
    Entry_14068A610* pData;
    unsigned long long nSize;
    Entry_14068A610* begin() const { return pData; }
    Entry_14068A610* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068A610* Circular(Entry_14068A610* pBegin, Entry_14068A610* pEnd, Entry_14068A610* pHint, int nKey, const Table_14068A610* pTable)
{
    Entry_14068A610* p = pHint;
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
struct Visit_14068A610
{
    Table_14068A610* pTable;                // 0x00
    Entry_14068A610** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14068A610& tComponent) const
    {
        Table_14068A610* p = pTable;
        const Span_14068A610& t = reinterpret_cast<const Span_14068A610&>(p->pEntries);
        Entry_14068A610* const pHint = *ppHint;
        Entry_14068A610* const pFirst = t.begin();
        Entry_14068A610* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140527DF0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14068A610&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014068A610
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14068A610>::each<Visit_14068A610>(Visit_14068A610) const;
