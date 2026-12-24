// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14068BC90
{
    float x;
    float y;
    float z;

    Component_14068BC90() {}   // keeps the copy an ordinary object, with no stack cookie
};

template<> template<> __declspec(noalias) Component_14068BC90* std::vector<Component_14068BC90>::_Emplace_reallocate<Component_14068BC90>(Component_14068BC90* const pWhere, Component_14068BC90&& tValue);   // 0x000000014068C230

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068BC90 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068BC90> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068BC90& tComponent)
    {
        tInstances.push_back(Component_14068BC90(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1404CCF20;
struct Registry_1404CCF20
{
    Pool_1404CCF20& Assure();   // 0x00000001404CCF20
};

struct Entry_14068BC90
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068BC90
{
    void* pUnk00;                           // 0x00
    Registry_1404CCF20* pRegistry;          // 0x08
    Entry_14068BC90* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068BC90* End() const { return pEntries + nEntries; }
};

struct Span_14068BC90
{
    Entry_14068BC90* pData;
    unsigned long long nSize;
    Entry_14068BC90* begin() const { return pData; }
    Entry_14068BC90* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068BC90* Circular(Entry_14068BC90* pBegin, Entry_14068BC90* pEnd, Entry_14068BC90* pHint, int nKey, const Table_14068BC90* pTable)
{
    Entry_14068BC90* p = pHint;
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
struct Visit_14068BC90
{
    Table_14068BC90* pTable;                // 0x00
    Entry_14068BC90** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14068BC90& tComponent) const
    {
        Table_14068BC90* p = pTable;
        const Span_14068BC90& t = reinterpret_cast<const Span_14068BC90&>(p->pEntries);
        Entry_14068BC90* const pHint = *ppHint;
        Entry_14068BC90* const pFirst = t.begin();
        Entry_14068BC90* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1404CCF20* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14068BC90&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014068BC90
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14068BC90>::each<Visit_14068BC90>(Visit_14068BC90) const;
