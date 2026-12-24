// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// A component with no members: only the entity is kept.
struct Component_140897B70
{
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it
template<> template<> entt::storage_traits<entt::entity, Component_140897B70>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140897B70>();   // 0x00000001404C8310
// iblis: differs EnTT's own name for it


struct Entry_140897B70
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140897B70
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_140897B70* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140897B70* End() const { return pEntries + nEntries; }
};

struct Span_140897B70
{
    Entry_140897B70* pData;
    unsigned long long nSize;
    Entry_140897B70* begin() const { return pData; }
    Entry_140897B70* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140897B70* Circular(Entry_140897B70* pBegin, Entry_140897B70* pEnd, Entry_140897B70* pHint, int nKey, const Table_140897B70* pTable)
{
    Entry_140897B70* p = pHint;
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
struct Visit_140897B70
{
    Table_140897B70* pTable;                // 0x00
    Entry_140897B70** ppHint;               // 0x08

     void operator()(entt::entity nKey) const
    {
        Table_140897B70* p = pTable;
        const Span_140897B70& t = reinterpret_cast<const Span_140897B70&>(p->pEntries);
        Entry_140897B70* const pHint = *ppHint;
                Entry_140897B70* pEntry = Circular(t.begin(), t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            entt::registry* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            pRegistry->emplace<Component_140897B70>(nEntity);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140897B70
template void entt::basic_view<entt::entity, entt::exclude_t<>, Component_140897B70>::each<Visit_140897B70>(Visit_140897B70) const;
