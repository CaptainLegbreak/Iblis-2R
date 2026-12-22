// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14070F240
{
    int aData[21];

    Component_14070F240() {}
    Component_14070F240(const Component_14070F240& t) = default;
};

struct Target_14070F240;
struct Pool_1401B2D50;
struct Registry_1401B2D50
{
    Pool_1401B2D50& Assure();   // 0x00000001401B2D50
};
// Gives the entity a default component and returns it.
Target_14070F240& sub_0000000140554000(Pool_1401B2D50& tPool, Registry_1401B2D50& tRegistry, unsigned int nEntity);   // 0x0000000140554000
struct Context_14070F240;
// Fills in the new component from the old one; false when there is nothing to keep.
bool sub_000000014070BFC0(Context_14070F240* pContext, int nKey, Component_14070F240 tFrom, Target_14070F240& tTo);   // 0x000000014070BFC0
struct Registry_1408342B0;
void sub_0000000140710410(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x0000000140710410

struct Entry_14070F240
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14070F240
{
    void* pUnk00;                           // 0x00
    Registry_1401B2D50* pRegistry;          // 0x08
    Entry_14070F240* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14070F240* End() const { return pEntries + nEntries; }
};

struct Span_14070F240
{
    Entry_14070F240* pData;
    unsigned long long nSize;
    Entry_14070F240* begin() const { return pData; }
    Entry_14070F240* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14070F240* Circular(Entry_14070F240* pBegin, Entry_14070F240* pEnd, Entry_14070F240* pHint, int nKey, const Table_14070F240* pTable)
{
    Entry_14070F240* p = pHint;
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
struct Visit_14070F240
{
    Table_14070F240* pTable;                // 0x00
    Entry_14070F240** ppHint;               // 0x08
    Context_14070F240* pContext;            // 0x10

    void operator()(entt::entity nKey, const Component_14070F240& tComponent) const
    {
        Table_14070F240* p = pTable;
        const Span_14070F240& t = reinterpret_cast<const Span_14070F240&>(p->pEntries);
        Entry_14070F240* const pHint = *ppHint;
        Entry_14070F240* const pFirst = t.begin();
        Entry_14070F240* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Registry_1401B2D50* const pRegistry = p->pRegistry;
            Pool_1401B2D50& tPool = pRegistry->Assure();
            Target_14070F240& tNew = sub_0000000140554000(tPool, *pRegistry, nEntity);
            if (!sub_000000014070BFC0(pContext, (int)(unsigned long long)&tNew, tComponent, tNew))
                sub_0000000140710410(reinterpret_cast<Registry_1408342B0*>(p->pRegistry), nEntity);
        }
    }
};

// 0x000000014070F240
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14070F240>::each<Visit_14070F240>(Visit_14070F240) const;
