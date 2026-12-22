// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1408C2E70
{
    int aValue[27];
};

template<> void std::vector<Component_1408C2E70>::push_back(Component_1408C2E70&& tValue);   // 0x00000001408C11A0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1408C2E70 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1408C2E70> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1408C2E70& tComponent)
    {
        tInstances.push_back(Component_1408C2E70(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A8CD0;
struct Registry_1405A8CD0
{
    Pool_1405A8CD0& Assure();   // 0x00000001405A8CD0
};

struct Entry_1408C2E70
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C2E70
{
    void* pUnk00;                           // 0x00
    Registry_1405A8CD0* pRegistry;          // 0x08
    Entry_1408C2E70* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C2E70* End() const { return pEntries + nEntries; }
};

struct Span_1408C2E70
{
    Entry_1408C2E70* pData;
    unsigned long long nSize;
    Entry_1408C2E70* begin() const { return pData; }
    Entry_1408C2E70* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C2E70* Circular(Entry_1408C2E70* pBegin, Entry_1408C2E70* pEnd, Entry_1408C2E70* pHint, int nKey, const Table_1408C2E70* pTable)
{
    Entry_1408C2E70* p = pHint;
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
struct Visit_1408C2E70
{
    Table_1408C2E70* pTable;                // 0x00
    Entry_1408C2E70** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1408C2E70& tComponent) const
    {
        Table_1408C2E70* p = pTable;
        const Span_1408C2E70& t = reinterpret_cast<const Span_1408C2E70&>(p->pEntries);
        Entry_1408C2E70* const pHint = *ppHint;
        Entry_1408C2E70* const pFirst = t.begin();
        Entry_1408C2E70* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405A8CD0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1408C2E70&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001408C2E70
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408C2E70>::each<Visit_1408C2E70>(Visit_1408C2E70) const;
