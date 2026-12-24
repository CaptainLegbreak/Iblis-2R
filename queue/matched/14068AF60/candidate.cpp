// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <new>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// The component's own move; it stands in a class of its own so that the copy can be named too.
struct Moved_14068AF60
{
    Moved_14068AF60(Moved_14068AF60&& t);   // 0x0000000140172870
};

struct Component_14068AF60
{
    alignas(8) char aData[0x110];

    Component_14068AF60(const Component_14068AF60& t);   // 0x000000014068CC20
    __forceinline Component_14068AF60(Component_14068AF60&& t) { new (this) Moved_14068AF60(reinterpret_cast<Moved_14068AF60&&>(t)); }
    Component_14068AF60& operator=(Component_14068AF60&& t);
    ~Component_14068AF60();   // 0x0000000140172910
};

template<> template<> Component_14068AF60* std::vector<Component_14068AF60>::_Emplace_reallocate<Component_14068AF60>(Component_14068AF60* const pWhere, Component_14068AF60&& tValue);   // 0x000000014068EDA0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068AF60 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068AF60> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068AF60& tComponent)
    {
        tInstances.push_back(Component_14068AF60(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140173C70;
struct Registry_140173C70
{
    Pool_140173C70& Assure();   // 0x0000000140173C70
};

struct Entry_14068AF60
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068AF60
{
    void* pUnk00;                           // 0x00
    Registry_140173C70* pRegistry;          // 0x08
    Entry_14068AF60* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068AF60* End() const { return pEntries + nEntries; }
};

struct Span_14068AF60
{
    Entry_14068AF60* pData;
    unsigned long long nSize;
    Entry_14068AF60* begin() const { return pData; }
    Entry_14068AF60* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068AF60* Circular(Entry_14068AF60* pBegin, Entry_14068AF60* pEnd, Entry_14068AF60* pHint, int nKey, const Table_14068AF60* pTable)
{
    Entry_14068AF60* p = pHint;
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
struct Visit_14068AF60
{
    Table_14068AF60* pTable;                // 0x00
    Entry_14068AF60** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14068AF60& tComponent) const
    {
        Table_14068AF60* p = pTable;
        const Span_14068AF60& t = reinterpret_cast<const Span_14068AF60&>(p->pEntries);
        Entry_14068AF60* const pHint = *ppHint;
        Entry_14068AF60* const pFirst = t.begin();
        Entry_14068AF60* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140173C70* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14068AF60&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014068AF60
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14068AF60>::each<Visit_14068AF60>(Visit_14068AF60) const;
