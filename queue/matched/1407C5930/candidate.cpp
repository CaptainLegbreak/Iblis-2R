// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1407C5930
{
    alignas(8) char aData[0xc8];
};

struct Component_1407B9970;
struct Registry_1407B9970;
struct Registry_1407C3170;
Component_1407B9970* sub_00000001407B9970(Registry_1407B9970* pRegistry, unsigned int nEntity);   // 0x00000001407B9970
void sub_00000001407C2CB0(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001407C2CB0
struct Context_1407C5930;
// Fills in the new component from the old one; false when there is nothing to keep.
bool sub_00000001407B9FF0(Context_1407C5930* pContext, int nKey, unsigned int nEntity, const Component_1407C5930& tFrom, Component_1407B9970* pTo);   // 0x00000001407B9FF0

struct Entry_1407C5930
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1407C5930
{
    void* pUnk00;                           // 0x00
    Registry_1407B9970* pRegistry;          // 0x08
    Entry_1407C5930* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C5930* End() const { return pEntries + nEntries; }
};

struct Span_1407C5930
{
    Entry_1407C5930* pData;
    unsigned long long nSize;
    Entry_1407C5930* begin() const { return pData; }
    Entry_1407C5930* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C5930* Circular(Entry_1407C5930* pBegin, Entry_1407C5930* pEnd, Entry_1407C5930* pHint, int nKey, const Table_1407C5930* pTable)
{
    Entry_1407C5930* p = pHint;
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

// What each call of the visitor shares: the table, where its last search ended, and the converter.
struct Visit_1407C5930
{
    Table_1407C5930* pTable;                // 0x00
    Entry_1407C5930** ppHint;               // 0x08
    Context_1407C5930* pContext;            // 0x10

    void operator()(entt::entity nKey, const Component_1407C5930& tComponent) const
    {
        Table_1407C5930* p = pTable;
        const Span_1407C5930& t = reinterpret_cast<const Span_1407C5930&>(p->pEntries);
        Entry_1407C5930* const pHint = *ppHint;
        Entry_1407C5930* const pFirst = t.begin();
        Entry_1407C5930* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Component_1407B9970* const pNew = sub_00000001407B9970(p->pRegistry, nEntity);
            if (!sub_00000001407B9FF0(pContext, (int)nKey, nEntity, tComponent, pNew))
                sub_00000001407C2CB0(reinterpret_cast<Registry_1407C3170*>(p->pRegistry), nEntity);
        }
    }
};

// 0x00000001407C5930
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1407C5930>::each<Visit_1407C5930>(Visit_1407C5930) const;
