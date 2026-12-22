// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1408C3110
{
    alignas(8) char aData[0x290];

    Component_1408C3110(const Component_1408C3110& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_1408C3110>>::construct<Component_1408C3110, const Component_1408C3110&>(std::allocator<Component_1408C3110>& tAllocator, Component_1408C3110* const pWhere, const Component_1408C3110& tValue);   // 0x00000001408C55B0
// iblis: differs the standard library's own name for it
template<> template<> Component_1408C3110* std::vector<Component_1408C3110>::_Emplace_reallocate<const Component_1408C3110&>(Component_1408C3110* const pWhere, const Component_1408C3110& tValue);   // 0x00000001408C8F70

struct Instances_1408C3110
{
    Component_1408C3110* pFirst;            // 0x00
    Component_1408C3110* pLast;             // 0x08
    Component_1408C3110* pEnd;              // 0x10

    void push_back(const Component_1408C3110& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_1408C3110>>::construct(*reinterpret_cast<std::allocator<Component_1408C3110>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_1408C3110>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1408C3110 : entt::basic_sparse_set<entt::entity>
{
    Instances_1408C3110 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1408C3110& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A6330;
struct Registry_1405A6330
{
    Pool_1405A6330& Assure();   // 0x00000001405A6330
};

struct Entry_1408C3110
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C3110
{
    void* pUnk00;                           // 0x00
    Registry_1405A6330* pRegistry;          // 0x08
    Entry_1408C3110* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C3110* End() const { return pEntries + nEntries; }
};

struct Span_1408C3110
{
    Entry_1408C3110* pData;
    unsigned long long nSize;
    Entry_1408C3110* begin() const { return pData; }
    Entry_1408C3110* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C3110* Circular(Entry_1408C3110* pBegin, Entry_1408C3110* pEnd, Entry_1408C3110* pHint, int nKey, const Table_1408C3110* pTable)
{
    Entry_1408C3110* p = pHint;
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
struct Visit_1408C3110
{
    Table_1408C3110* pTable;                // 0x00
    Entry_1408C3110** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1408C3110& tComponent) const
    {
        Table_1408C3110* p = pTable;
        const Span_1408C3110& t = reinterpret_cast<const Span_1408C3110&>(p->pEntries);
        Entry_1408C3110* const pHint = *ppHint;
        Entry_1408C3110* const pFirst = t.begin();
        Entry_1408C3110* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405A6330* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1408C3110&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001408C3110
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408C3110>::each<Visit_1408C3110>(Visit_1408C3110) const;
