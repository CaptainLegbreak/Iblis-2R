// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1406FB210
{
    alignas(8) char aData[0x20];

    Component_1406FB210(const Component_1406FB210& t);
};

struct Storage_1406FB210;
// Adds the component to its pool for the entity.
void sub_00000001406FC540(Storage_1406FB210* pStorage, entt::entity nEntity, const Component_1406FB210& tValue);   // 0x00000001406FC540

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FB210 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FB210> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FB210& tComponent)
    {
        sub_00000001406FC540(this, nEntity, tComponent);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140592570;
struct Registry_140592570
{
    Pool_140592570& Assure();   // 0x0000000140592570
};

struct Entry_1406FB210
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FB210
{
    void* pUnk00;                           // 0x00
    Registry_140592570* pRegistry;          // 0x08
    Entry_1406FB210* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FB210* End() const { return pEntries + nEntries; }
};

struct Span_1406FB210
{
    Entry_1406FB210* pData;
    unsigned long long nSize;
    Entry_1406FB210* begin() const { return pData; }
    Entry_1406FB210* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FB210* Circular(Entry_1406FB210* pBegin, Entry_1406FB210* pEnd, Entry_1406FB210* pHint, int nKey, const Table_1406FB210* pTable)
{
    Entry_1406FB210* p = pHint;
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
struct Visit_1406FB210
{
    Table_1406FB210* pTable;                // 0x00
    Entry_1406FB210** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1406FB210& tComponent) const
    {
        Table_1406FB210* p = pTable;
        const Span_1406FB210& t = reinterpret_cast<const Span_1406FB210&>(p->pEntries);
        Entry_1406FB210* const pHint = *ppHint;
        Entry_1406FB210* const pFirst = t.begin();
        Entry_1406FB210* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140592570* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1406FB210&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001406FB210
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1406FB210>::each<Visit_1406FB210>(Visit_1406FB210) const;
