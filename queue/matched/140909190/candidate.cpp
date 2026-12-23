// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// A component with no members: only the entity is kept.
struct Component_140909190
{
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140909190>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140909190>();   // 0x0000000140536BB0
// iblis: differs EnTT's own name for it


struct Entry_140909190
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140909190
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_140909190* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140909190* End() const { return pEntries + nEntries; }
};

struct Span_140909190
{
    Entry_140909190* pData;
    unsigned long long nSize;
    Entry_140909190* begin() const { return pData; }
    Entry_140909190* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140909190* Circular(Entry_140909190* pBegin, Entry_140909190* pEnd, Entry_140909190* pHint, int nKey, const Table_140909190* pTable)
{
    Entry_140909190* p = pHint;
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

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_140909190
{
    Table_140909190* pTable;                // 0x00
    Entry_140909190** ppHint;               // 0x08

     void operator()(entt::entity nKey) const
    {
        Table_140909190* p = pTable;
        const Span_140909190& t = reinterpret_cast<const Span_140909190&>(p->pEntries);
        Entry_140909190* const pHint = *ppHint;
                Entry_140909190* pEntry = Circular(t.begin(), t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            entt::registry* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            pRegistry->emplace<Component_140909190>(nEntity);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140909190
template void entt::basic_view<entt::entity, entt::exclude_t<>, Component_140909190>::each<Visit_140909190>(Visit_140909190) const;
