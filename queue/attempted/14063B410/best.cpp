// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14063B410
{
    bool bValue00;                          // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
    int nValue0C;                           // 0x0C
    int nValue10;                           // 0x10
    char pad14[0x550 - 0x14];
};
struct Target_14063B410
{
    bool bValue00;                          // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
    int nValue0C;                           // 0x0C
    int nValue10;                           // 0x10
    const Component_14063B410* pSource;         // 0x18
};

struct Pool_1405A6DB0;
struct Registry_1405A6DB0
{
    Pool_1405A6DB0& Assure();   // 0x00000001405A6DB0
};
// Gives the entity a default component and returns it.
Target_14063B410& sub_0000000140620F50(Pool_1405A6DB0& tPool, Registry_1405A6DB0& tRegistry, unsigned int nEntity);   // 0x0000000140620F50
void sub_00000001406210E0(void* pSource, int nValue);   // 0x00000001406210E0
struct Context_14063B410
{
    void* p00;                              // 0x00
    void* pSource;                          // 0x08
};

struct Entry_14063B410
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14063B410
{
    void* pUnk00;                           // 0x00
    Registry_1405A6DB0* pRegistry;          // 0x08
    Entry_14063B410* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14063B410* End() const { return pEntries + nEntries; }
};

struct Span_14063B410
{
    Entry_14063B410* pData;
    unsigned long long nSize;
    Entry_14063B410* begin() const { return pData; }
    Entry_14063B410* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14063B410* Circular(Entry_14063B410* pBegin, Entry_14063B410* pEnd, Entry_14063B410* pHint, int nKey, const Table_14063B410* pTable, const unsigned long long nCount)
{
    Entry_14063B410* p = pHint;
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
struct Visit_14063B410
{
    Table_14063B410* pTable;                // 0x00
    Entry_14063B410** ppHint;               // 0x08
    Context_14063B410** ppContext;          // 0x10

    void operator()(entt::entity nKey, const Component_14063B410& tComponent) const
    {
        Table_14063B410* p = pTable;
        const Span_14063B410& t = reinterpret_cast<const Span_14063B410&>(p->pEntries);
        Entry_14063B410* const pHint = *ppHint;
        struct Held { Entry_14063B410* v; };
        const unsigned long long nHeld = p->nEntries; struct HeldCount { unsigned long long v; }; HeldCount tHeld; tHeld.v = nHeld; Held tHint; tHint.v = pHint; Held tFirst; tFirst.v = t.begin(); Held tLast; tLast.v = t.end();
        Entry_14063B410* pEntry = Circular(t.begin(), tLast.v, pHint, (int)nKey, p, nHeld);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            Registry_1405A6DB0* const pRegistry = p->pRegistry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Pool_1405A6DB0& tPool = pRegistry->Assure();
            Target_14063B410& tNew = sub_0000000140620F50(tPool, *pRegistry, nEntity);
            tNew.bValue00 = tComponent.bValue00;
            tNew.nValue04 = tComponent.nValue04;
            tNew.nValue08 = tComponent.nValue08;
            tNew.nValue0C = tComponent.nValue0C;
            tNew.nValue10 = tComponent.nValue10;
            tNew.pSource = &tComponent;
            sub_00000001406210E0((*ppContext)->pSource, (int)nEntity);
        }
    }
};

// 0x000000014063B410
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14063B410>::each<Visit_14063B410>(Visit_14063B410) const;
