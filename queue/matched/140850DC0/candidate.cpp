// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140850DC0
{
    float x;
    float y;
    float z;

    Component_140850DC0() {}   // keeps the copy an ordinary object, with no stack cookie
};

template<> template<> __declspec(noalias) Component_140850DC0* std::vector<Component_140850DC0>::_Emplace_reallocate<Component_140850DC0>(Component_140850DC0* const pWhere, Component_140850DC0&& tValue);   // 0x0000000140858110

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140850DC0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140850DC0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140850DC0& tComponent)
    {
        tInstances.push_back(Component_140850DC0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14051E790;
struct Registry_14051E790
{
    Pool_14051E790& Assure();   // 0x000000014051E790
};

struct Entry_140850DC0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140850DC0
{
    void* pUnk00;                           // 0x00
    Registry_14051E790* pRegistry;          // 0x08
    Entry_140850DC0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140850DC0* End() const { return pEntries + nEntries; }
};

struct Span_140850DC0
{
    Entry_140850DC0* pData;
    unsigned long long nSize;
    Entry_140850DC0* begin() const { return pData; }
    Entry_140850DC0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140850DC0* Circular(Entry_140850DC0* pBegin, Entry_140850DC0* pEnd, Entry_140850DC0* pHint, int nKey, const Table_140850DC0* pTable)
{
    Entry_140850DC0* p = pHint;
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
struct Visit_140850DC0
{
    Table_140850DC0* pTable;                // 0x00
    Entry_140850DC0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_140850DC0& tComponent) const
    {
        Table_140850DC0* p = pTable;
        const Span_140850DC0& t = reinterpret_cast<const Span_140850DC0&>(p->pEntries);
        Entry_140850DC0* const pHint = *ppHint;
        Entry_140850DC0* const pFirst = t.begin();
        Entry_140850DC0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14051E790* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_140850DC0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140850DC0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140850DC0>::each<Visit_140850DC0>(Visit_140850DC0) const;
