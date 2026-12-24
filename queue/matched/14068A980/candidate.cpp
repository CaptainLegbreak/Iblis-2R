// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14068A980
{
    alignas(8) char aData[0x290];

    Component_14068A980(const Component_14068A980& t);
};

// A vector's way to copy a component into sub_000000014068CA60 (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_14068A980>>::construct<Component_14068A980, const Component_14068A980&>(std::allocator<Component_14068A980>& tAllocator, Component_14068A980* const pWhere, const Component_14068A980& tValue);   // 0x000000014068CA60
// iblis: differs the standard library's own name for it
template<> template<> Component_14068A980* std::vector<Component_14068A980>::_Emplace_reallocate<const Component_14068A980&>(Component_14068A980* const pWhere, const Component_14068A980& tValue);   // 0x000000014068D760

struct Instances_14068A980
{
    Component_14068A980* pFirst;            // 0x00
    Component_14068A980* pLast;             // 0x08
    Component_14068A980* pEnd;              // 0x10

    void push_back(const Component_14068A980& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_14068A980>>::construct(*reinterpret_cast<std::allocator<Component_14068A980>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_14068A980>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068A980 : entt::basic_sparse_set<entt::entity>
{
    Instances_14068A980 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068A980& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14051EBB0;
struct Registry_14051EBB0
{
    Pool_14051EBB0& Assure();   // 0x000000014051EBB0
};

struct Entry_14068A980
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068A980
{
    void* pUnk00;                           // 0x00
    Registry_14051EBB0* pRegistry;          // 0x08
    Entry_14068A980* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068A980* End() const { return pEntries + nEntries; }
};

struct Span_14068A980
{
    Entry_14068A980* pData;
    unsigned long long nSize;
    Entry_14068A980* begin() const { return pData; }
    Entry_14068A980* end() const { return pData + nSize; }
};

// Looks for the key from the sub_000000014068CA60 of the last hit to the end, then from the start up to that sub_000000014068CA60.
static __forceinline Entry_14068A980* Circular(Entry_14068A980* pBegin, Entry_14068A980* pEnd, Entry_14068A980* pHint, int nKey, const Table_14068A980* pTable)
{
    Entry_14068A980* p = pHint;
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
struct Visit_14068A980
{
    Table_14068A980* pTable;                // 0x00
    Entry_14068A980** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14068A980& tComponent) const
    {
        Table_14068A980* p = pTable;
        const Span_14068A980& t = reinterpret_cast<const Span_14068A980&>(p->pEntries);
        Entry_14068A980* const pHint = *ppHint;
        Entry_14068A980* const pFirst = t.begin();
        Entry_14068A980* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14051EBB0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14068A980&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014068A980
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14068A980>::each<Visit_14068A980>(Visit_14068A980) const;
