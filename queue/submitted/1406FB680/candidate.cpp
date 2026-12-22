// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1406FB680
{
    unsigned long long nValue;
};

template<> void std::vector<Component_1406FB680>::push_back(Component_1406FB680&& tValue);   // 0x000000014061D980

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FB680 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FB680> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FB680& tComponent)
    {
        tInstances.push_back(Component_1406FB680(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140594EF0;
struct Registry_140594EF0
{
    Pool_140594EF0& Assure();   // 0x0000000140594EF0
};

struct Entry_1406FB680
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FB680
{
    void* pUnk00;                           // 0x00
    Registry_140594EF0* pRegistry;          // 0x08
    Entry_1406FB680* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FB680* End() const { return pEntries + nEntries; }
};

struct Span_1406FB680
{
    Entry_1406FB680* pData;
    unsigned long long nSize;
    Entry_1406FB680* begin() const { return pData; }
    Entry_1406FB680* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FB680* Circular(Entry_1406FB680* pBegin, Entry_1406FB680* pEnd, Entry_1406FB680* pHint, int nKey, const Table_1406FB680* pTable)
{
    Entry_1406FB680* p = pHint;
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
struct Visit_1406FB680
{
    Table_1406FB680* pTable;                // 0x00
    Entry_1406FB680** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1406FB680& tComponent) const
    {
        Table_1406FB680* p = pTable;
        const Span_1406FB680& t = reinterpret_cast<const Span_1406FB680&>(p->pEntries);
        Entry_1406FB680* const pHint = *ppHint;
        Entry_1406FB680* const pFirst = t.begin();
        Entry_1406FB680* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140594EF0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1406FB680&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001406FB680
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1406FB680>::each<Visit_1406FB680>(Visit_1406FB680) const;
