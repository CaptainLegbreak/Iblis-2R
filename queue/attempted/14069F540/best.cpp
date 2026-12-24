// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14069F540
{
    int aData[21];

    Component_14069F540() {}
    Component_14069F540(const Component_14069F540& t) = default;
};

struct Target_14069F540;
struct Pool_140175400;
struct Registry_140175400
{
    Pool_140175400& Assure();   // 0x0000000140175400
};
// Gives the entity a default component and returns it.
Target_14069F540& sub_00000001404E5750(Pool_140175400& tPool, Registry_140175400& tRegistry, unsigned int nEntity);   // 0x00000001404E5750
struct Context_14069F540;
// Fills in the new component from the old one; false when there is nothing to keep.
bool sub_000000014069C2F0(Context_14069F540* pContext, int nKey, Component_14069F540 tFrom, Target_14069F540& tTo);   // 0x000000014069C2F0
struct Registry_1407C3170;
void sub_00000001406A0710(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001406A0710

struct Entry_14069F540
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14069F540
{
    void* pUnk00;                           // 0x00
    Registry_140175400* pRegistry;          // 0x08
    Entry_14069F540* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14069F540* End() const { return pEntries + nEntries; }
};

struct Span_14069F540
{
    Entry_14069F540* pData;
    unsigned long long nSize;
    Entry_14069F540* begin() const { return pData; }
    Entry_14069F540* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14069F540* Circular(Entry_14069F540* pBegin, Entry_14069F540* pEnd, Entry_14069F540* pHint, int nKey, const Table_14069F540* pTable)
{
    Entry_14069F540* p = pHint;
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

// What each call of the visitor shares: the table, where its last search ended, and who takes the new component.
struct Visit_14069F540
{
    Table_14069F540* pTable;                // 0x00
    Entry_14069F540** ppHint;               // 0x08
    Context_14069F540* pContext;            // 0x10

    void operator()(entt::entity nKey, const Component_14069F540& tComponent) const
    {
        Table_14069F540* p = pTable;
        const Span_14069F540& t = reinterpret_cast<const Span_14069F540&>(p->pEntries);
        Entry_14069F540* const pHint = *ppHint;
        Entry_14069F540* const pFirst = t.begin();
        Entry_14069F540* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Registry_140175400* const pRegistry = p->pRegistry;
            Pool_140175400& tPool = pRegistry->Assure();
            Target_14069F540& tNew = sub_00000001404E5750(tPool, *pRegistry, nEntity);
            if (!sub_000000014069C2F0(pContext, (int)(unsigned long long)&tNew, tComponent, tNew))
                sub_00000001406A0710(reinterpret_cast<Registry_1407C3170*>(p->pRegistry), nEntity);
        }
    }
};

// 0x000000014069F540
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14069F540>::each<Visit_14069F540>(Visit_14069F540) const;
