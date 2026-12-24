// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140897D10
{
    alignas(8) char aData[0x58];
};

struct Pool_140523940;
struct Registry_140523940
{
    Pool_140523940& Assure();   // 0x0000000140523940
};
// Gives the entity a default component and returns it.
Component_140897D10& sub_00000001404F0670(Pool_140523940& tPool, Registry_140523940& tRegistry, unsigned int nEntity);   // 0x00000001404F0670
__forceinline Component_140897D10& Emplace(Registry_140523940& tRegistry, unsigned int nEntity) { return sub_00000001404F0670(tRegistry.Assure(), tRegistry, nEntity); }
__forceinline Component_140897D10& Emplace2(Pool_140523940& tPool, Registry_140523940& tRegistry, unsigned int nEntity) { return sub_00000001404F0670(tPool, tRegistry, nEntity); }
void sub_00000001400648B0(Component_140897D10* pTo, void* pData, unsigned long long nSize);   // 0x00000001400648B0
// iblis: differs the arguments are the ones this copy passes: the target, the data and its size

struct Entry_140897D10
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140897D10
{
    void* pUnk00;                           // 0x00
    Registry_140523940* pRegistry;          // 0x08
    Entry_140897D10* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140897D10* End() const { return pEntries + nEntries; }
};

struct Span_140897D10
{
    Entry_140897D10* pData;
    unsigned long long nSize;
    Entry_140897D10* begin() const { return pData; }
    Entry_140897D10* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140897D10* Circular(Entry_140897D10* pBegin, Entry_140897D10* pEnd, Entry_140897D10* pHint, int nKey, const Table_140897D10* pTable)
{
    Entry_140897D10* p = pHint;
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
struct Visit_140897D10
{
    Table_140897D10* pTable;                // 0x00
    Entry_140897D10** ppHint;               // 0x08

    void operator()(entt::entity nKey, const Component_140897D10& tComponent) const
    {
        Table_140897D10* p = pTable;
        const Span_140897D10& t = reinterpret_cast<const Span_140897D10&>(p->pEntries);
        Entry_140897D10* const pHint = *ppHint;
        Entry_140897D10* const pFirst = t.begin();
        Entry_140897D10* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            *ppHint = pEntry;
            Registry_140523940* const pRegistry = p->pRegistry;
            const unsigned int nEntity = (unsigned int)pEntry->nEntity;
            Pool_140523940& tPool = pRegistry->Assure();
            Component_140897D10& tNew = sub_00000001404F0670(tPool, *pRegistry, nEntity);
            if (&tNew != &tComponent)
                sub_00000001400648B0(&tNew, reinterpret_cast<void* const*>(&tComponent)[0], reinterpret_cast<const unsigned long long*>(&tComponent)[1]);
        }
    }
};

// 0x0000000140897D10
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140897D10>::each<Visit_140897D10>(Visit_140897D10) const;
