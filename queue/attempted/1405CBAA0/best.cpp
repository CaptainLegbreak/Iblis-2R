// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405CBAA0
{
    bool bValue00;                          // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
    int nValue0C;                           // 0x0C
    int nValue10;                           // 0x10
    char pad14[0x550 - 0x14];
};
struct Target_1405CBAA0
{
    bool bValue00;                          // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
    int nValue0C;                           // 0x0C
    int nValue10;                           // 0x10
    const Component_1405CBAA0* pSource;         // 0x18
};

struct Pool_140538480;
struct Registry_140538480
{
    Pool_140538480& Assure();   // 0x0000000140538480
};
// Gives the entity a default component and returns it.
Target_1405CBAA0& sub_00000001405B1600(Pool_140538480& tPool, Registry_140538480& tRegistry, unsigned int nEntity);   // 0x00000001405B1600
void sub_00000001405B1790(void* pSource, int nValue);   // 0x00000001405B1790
struct Context_1405CBAA0
{
    void* p00;                              // 0x00
    void* pSource;                          // 0x08
};

struct Entry_1405CBAA0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405CBAA0
{
    void* pUnk00;                           // 0x00
    Registry_140538480* pRegistry;          // 0x08
    Entry_1405CBAA0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405CBAA0* End() const { return pEntries + nEntries; }
};

struct Span_1405CBAA0
{
    Entry_1405CBAA0* pData;
    unsigned long long nSize;
    Entry_1405CBAA0* begin() const { return pData; }
    Entry_1405CBAA0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405CBAA0* Circular(Entry_1405CBAA0* pBegin, Entry_1405CBAA0* pEnd, Entry_1405CBAA0* pHint, int nKey, const Table_1405CBAA0* pTable, const unsigned long long nCount)
{
    Entry_1405CBAA0* p = pHint;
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
            return pTable->pEntries + nCount;
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, where its last search ended, and who takes the new component.
struct Visit_1405CBAA0
{
    Table_1405CBAA0* pTable;                // 0x00
    Entry_1405CBAA0** ppHint;               // 0x08
    Context_1405CBAA0** ppContext;          // 0x10

    void operator()(entt::entity nKey, const Component_1405CBAA0& tComponent) const
    {
        Table_1405CBAA0* p = pTable;
        const Span_1405CBAA0& t = reinterpret_cast<const Span_1405CBAA0&>(p->pEntries);
        Entry_1405CBAA0* const pHint = *ppHint;
        struct Held { Entry_1405CBAA0* v; };
        const unsigned long long nHeld = p->nEntries; struct HeldCount { unsigned long long v; }; HeldCount tHeld; tHeld.v = nHeld; Held tHint; tHint.v = pHint; Held tFirst; tFirst.v = t.begin(); Held tLast; tLast.v = t.end();
        Entry_1405CBAA0* pEntry = Circular(t.begin(), tLast.v, pHint, (int)nKey, p, nHeld);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            Registry_140538480* const pRegistry = p->pRegistry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Pool_140538480& tPool = pRegistry->Assure();
            Target_1405CBAA0& tNew = sub_00000001405B1600(tPool, *pRegistry, nEntity);
            tNew.bValue00 = tComponent.bValue00;
            tNew.nValue04 = tComponent.nValue04;
            tNew.nValue08 = tComponent.nValue08;
            tNew.nValue0C = tComponent.nValue0C;
            tNew.nValue10 = tComponent.nValue10;
            tNew.pSource = &tComponent;
            sub_00000001405B1790((*ppContext)->pSource, (int)nEntity);
        }
    }
};

// 0x00000001405CBAA0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405CBAA0>::each<Visit_1405CBAA0>(Visit_1405CBAA0) const;
