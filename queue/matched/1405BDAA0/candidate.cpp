// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405BDAA0
{
    float fValue;                           // 0x00
};

template<> void std::vector<Component_1405BDAA0>::push_back(Component_1405BDAA0&& tValue);   // 0x000000014059CE40

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BDAA0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405BDAA0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BDAA0& tComponent)
    {
        tInstances.push_back(Component_1405BDAA0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14054AEA0;
struct Registry_14054AEA0
{
    Pool_14054AEA0& Assure();   // 0x000000014054AEA0
};

struct Entry_1405BDAA0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BDAA0
{
    void* pUnk00;                           // 0x00
    Registry_14054AEA0* pRegistry;          // 0x08
    Entry_1405BDAA0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BDAA0* End() const { return pEntries + nEntries; }
};

struct Span_1405BDAA0
{
    Entry_1405BDAA0* pData;
    unsigned long long nSize;
    Entry_1405BDAA0* begin() const { return pData; }
    Entry_1405BDAA0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BDAA0* Circular(Entry_1405BDAA0* pBegin, Entry_1405BDAA0* pEnd, Entry_1405BDAA0* pHint, int nKey, const Table_1405BDAA0* pTable)
{
    Entry_1405BDAA0* p = pHint;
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
struct Visit_1405BDAA0
{
    Table_1405BDAA0* pTable;                // 0x00
    Entry_1405BDAA0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1405BDAA0& tComponent) const
    {
        Table_1405BDAA0* p = pTable;
        const Span_1405BDAA0& t = reinterpret_cast<const Span_1405BDAA0&>(p->pEntries);
        Entry_1405BDAA0* const pHint = *ppHint;
        Entry_1405BDAA0* const pFirst = t.begin();
        Entry_1405BDAA0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14054AEA0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BDAA0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BDAA0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405BDAA0>::each<Visit_1405BDAA0>(Visit_1405BDAA0) const;
