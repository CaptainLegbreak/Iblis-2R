// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140909330
{
    alignas(8) char aData[0x58];
};

struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& Assure();   // 0x00000001405922D0
};
// Gives the entity a default component and returns it.
Component_140909330& sub_000000014055EFE0(Pool_1405922D0& tPool, Registry_1405922D0& tRegistry, unsigned int nEntity);   // 0x000000014055EFE0
__forceinline Component_140909330& Emplace(Registry_1405922D0& tRegistry, unsigned int nEntity) { return sub_000000014055EFE0(tRegistry.Assure(), tRegistry, nEntity); }
__forceinline Component_140909330& Emplace2(Pool_1405922D0& tPool, Registry_1405922D0& tRegistry, unsigned int nEntity) { return sub_000000014055EFE0(tPool, tRegistry, nEntity); }
void sub_0000000140069E00(Component_140909330* pTo, void* pData, unsigned long long nSize);   // 0x0000000140069E00
// iblis: differs the arguments are the ones this copy passes: the target, the data and its size

struct Entry_140909330
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140909330
{
    void* pUnk00;                           // 0x00
    Registry_1405922D0* pRegistry;          // 0x08
    Entry_140909330* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140909330* End() const { return pEntries + nEntries; }
};

struct Span_140909330
{
    Entry_140909330* pData;
    unsigned long long nSize;
    Entry_140909330* begin() const { return pData; }
    Entry_140909330* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140909330* Circular(Entry_140909330* pBegin, Entry_140909330* pEnd, Entry_140909330* pHint, int nKey, const Table_140909330* pTable)
{
    Entry_140909330* p = pHint;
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

// What each call of the visitor shares: the table, where its last search ended.
struct Visit_140909330
{
    Table_140909330* pTable;                // 0x00
    Entry_140909330** ppHint;               // 0x08

    void operator()(entt::entity nKey, const Component_140909330& tComponent) const
    {
        Table_140909330* p = pTable;
        const Span_140909330& t = reinterpret_cast<const Span_140909330&>(p->pEntries);
        Entry_140909330* const pHint = *ppHint;
        Entry_140909330* const pFirst = t.begin();
        Entry_140909330* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            Registry_1405922D0* const pRegistry = p->pRegistry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Pool_1405922D0& tPool = pRegistry->Assure();
            Component_140909330& tNew = sub_000000014055EFE0(tPool, *pRegistry, nEntity);
            if (&tNew != &tComponent)
                sub_0000000140069E00(&tNew, reinterpret_cast<void* const*>(&tComponent)[0], reinterpret_cast<const unsigned long long*>(&tComponent)[1]);
        }
    }
};

// 0x0000000140909330
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140909330>::each<Visit_140909330>(Visit_140909330) const;
