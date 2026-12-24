// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1407C5B20
{
    alignas(8) char aData[0x20];
};

struct Component_1407B9870;
struct Registry_140538060;
struct Registry_1407C3170;
Component_1407B9870* sub_00000001407B9870(Registry_140538060* pRegistry, unsigned int nEntity);   // 0x00000001407B9870
void sub_00000001407C1F80(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001407C1F80
struct Context_1407C5B20;
// Fills in the new component from the old one; false when there is nothing to keep.
bool sub_00000001407BA3E0(Context_1407C5B20* pContext, unsigned int nEntity, const Component_1407C5B20& tFrom, Component_1407B9870* pTo);   // 0x00000001407BA3E0

struct Entry_1407C5B20
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1407C5B20
{
    void* pUnk00;                           // 0x00
    Registry_140538060* pRegistry;          // 0x08
    Entry_1407C5B20* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C5B20* End() const { return pEntries + nEntries; }
};

struct Span_1407C5B20
{
    Entry_1407C5B20* pData;
    unsigned long long nSize;
    Entry_1407C5B20* begin() const { return pData; }
    Entry_1407C5B20* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C5B20* Circular(Entry_1407C5B20* pBegin, Entry_1407C5B20* pEnd, Entry_1407C5B20* pHint, int nKey, const Table_1407C5B20* pTable)
{
    Entry_1407C5B20* p = pHint;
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

// What each call of the visitor shares: the table, where its last search ended, and the converter.
struct Visit_1407C5B20
{
    Table_1407C5B20* pTable;                // 0x00
    Entry_1407C5B20** ppHint;               // 0x08
    Context_1407C5B20* pContext;            // 0x10

    void operator()(entt::entity nKey, const Component_1407C5B20& tComponent) const
    {
        Table_1407C5B20* p = pTable;
        const Span_1407C5B20& t = reinterpret_cast<const Span_1407C5B20&>(p->pEntries);
        Entry_1407C5B20* const pHint = *ppHint;
        Entry_1407C5B20* const pFirst = t.begin();
        Entry_1407C5B20* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Component_1407B9870* const pNew = sub_00000001407B9870(p->pRegistry, nEntity);
            if (!sub_00000001407BA3E0(pContext, nEntity, tComponent, pNew))
                sub_00000001407C1F80(reinterpret_cast<Registry_1407C3170*>(p->pRegistry), nEntity);
        }
    }
};

// 0x00000001407C5B20
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1407C5B20>::each<Visit_1407C5B20>(Visit_1407C5B20) const;
