// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1406FB430
{
    float x;
    float y;
    float z;

    Component_1406FB430() {}   // keeps the copy an ordinary object, with no stack cookie
};

template<> template<> __declspec(noalias) Component_1406FB430* std::vector<Component_1406FB430>::_Emplace_reallocate<Component_1406FB430>(Component_1406FB430* const pWhere, Component_1406FB430&& tValue);   // 0x00000001406FBE60

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FB430 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FB430> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FB430& tComponent)
    {
        tInstances.push_back(Component_1406FB430(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14058F7B0;
struct Registry_14058F7B0
{
    Pool_14058F7B0& sub_000000014058F7B0();   // 0x000000014058F7B0
};

struct Entry_1406FB430
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FB430
{
    void* pUnk00;                           // 0x00
    Registry_14058F7B0* pRegistry;          // 0x08
    Entry_1406FB430* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FB430* End() const
{
    return pEntries + nEntries;
}
};

struct Span_1406FB430
{
    Entry_1406FB430* pData;
    unsigned long long nSize;
    Entry_1406FB430* begin() const
{
    return pData;
}
    Entry_1406FB430* end() const
{
    return pData + nSize;
}
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FB430* Circular(Entry_1406FB430* pBegin, Entry_1406FB430* pEnd, Entry_1406FB430* pHint, int nKey, const Table_1406FB430* pTable)
{
    Entry_1406FB430* p = pHint;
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
struct Visit_1406FB430
{
    Table_1406FB430* pTable;                // 0x00
    Entry_1406FB430** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1406FB430& tComponent) const
    {
        Table_1406FB430* p = pTable;
        const Span_1406FB430& t = reinterpret_cast<const Span_1406FB430&>(p->pEntries);
        Entry_1406FB430* const pHint = *ppHint;
        Entry_1406FB430* const pFirst = t.begin();
        Entry_1406FB430* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14058F7B0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1406FB430&>(pRegistry->sub_000000014058F7B0()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001406FB430
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1406FB430>::each<Visit_1406FB430>(Visit_1406FB430) const;
