// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140851970
{
    int aValue[27];
};

template<> void std::vector<Component_140851970>::push_back(Component_140851970&& tValue);   // 0x000000014084FCA0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140851970 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140851970> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140851970& tComponent)
    {
        tInstances.push_back(Component_140851970(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14053A3A0;
struct Registry_14053A3A0
{
    Pool_14053A3A0& Assure();   // 0x000000014053A3A0
};

struct Entry_140851970
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140851970
{
    void* pUnk00;                           // 0x00
    Registry_14053A3A0* pRegistry;          // 0x08
    Entry_140851970* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140851970* End() const { return pEntries + nEntries; }
};

struct Span_140851970
{
    Entry_140851970* pData;
    unsigned long long nSize;
    Entry_140851970* begin() const { return pData; }
    Entry_140851970* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140851970* Circular(Entry_140851970* pBegin, Entry_140851970* pEnd, Entry_140851970* pHint, int nKey, const Table_140851970* pTable)
{
    Entry_140851970* p = pHint;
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

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_140851970
{
    Table_140851970* pTable;                // 0x00
    Entry_140851970** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_140851970& tComponent) const
    {
        Table_140851970* p = pTable;
        const Span_140851970& t = reinterpret_cast<const Span_140851970&>(p->pEntries);
        Entry_140851970* const pHint = *ppHint;
        Entry_140851970* const pFirst = t.begin();
        Entry_140851970* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14053A3A0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_140851970&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140851970
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140851970>::each<Visit_140851970>(Visit_140851970) const;
