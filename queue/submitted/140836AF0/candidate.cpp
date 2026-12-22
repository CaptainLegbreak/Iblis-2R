// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140836AF0
{
    alignas(8) char aData[0xc8];
};

struct Component_14082AAB0;
struct Registry_14082AAB0;
struct Registry_1408342B0;
Component_14082AAB0* sub_000000014082AAB0(Registry_14082AAB0* pRegistry, unsigned int nEntity);   // 0x000000014082AAB0
void sub_0000000140833DF0(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x0000000140833DF0
struct Context_140836AF0;
// Fills in the new component from the old one; false when there is nothing to keep.
bool sub_000000014082B130(Context_140836AF0* pContext, int nKey, unsigned int nEntity, const Component_140836AF0& tFrom, Component_14082AAB0* pTo);   // 0x000000014082B130

struct Entry_140836AF0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140836AF0
{
    void* pUnk00;                           // 0x00
    Registry_14082AAB0* pRegistry;          // 0x08
    Entry_140836AF0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140836AF0* End() const { return pEntries + nEntries; }
};

struct Span_140836AF0
{
    Entry_140836AF0* pData;
    unsigned long long nSize;
    Entry_140836AF0* begin() const { return pData; }
    Entry_140836AF0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140836AF0* Circular(Entry_140836AF0* pBegin, Entry_140836AF0* pEnd, Entry_140836AF0* pHint, int nKey, const Table_140836AF0* pTable)
{
    Entry_140836AF0* p = pHint;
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
struct Visit_140836AF0
{
    Table_140836AF0* pTable;                // 0x00
    Entry_140836AF0** ppHint;               // 0x08
    Context_140836AF0* pContext;            // 0x10

    void operator()(entt::entity nKey, const Component_140836AF0& tComponent) const
    {
        Table_140836AF0* p = pTable;
        const Span_140836AF0& t = reinterpret_cast<const Span_140836AF0&>(p->pEntries);
        Entry_140836AF0* const pHint = *ppHint;
        Entry_140836AF0* const pFirst = t.begin();
        Entry_140836AF0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Component_14082AAB0* const pNew = sub_000000014082AAB0(p->pRegistry, nEntity);
            if (!sub_000000014082B130(pContext, (int)nKey, nEntity, tComponent, pNew))
                sub_0000000140833DF0(reinterpret_cast<Registry_1408342B0*>(p->pRegistry), nEntity);
        }
    }
};

// 0x0000000140836AF0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140836AF0>::each<Visit_140836AF0>(Visit_140836AF0) const;
