// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14054E0B0
{
    alignas(8) char aData[0x6A0];

    Component_14054E0B0(const Component_14054E0B0& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_14054E0B0>>::construct<Component_14054E0B0, const Component_14054E0B0&>(std::allocator<Component_14054E0B0>& tAllocator, Component_14054E0B0* const pWhere, const Component_14054E0B0& tValue);   // 0x0000000140557FA0
// iblis: differs the standard library's own name for it
template<> template<> Component_14054E0B0* std::vector<Component_14054E0B0>::_Emplace_reallocate<const Component_14054E0B0&>(Component_14054E0B0* const pWhere, const Component_14054E0B0& tValue);   // 0x0000000140558110

struct Instances_14054E0B0
{
    Component_14054E0B0* pFirst;            // 0x00
    Component_14054E0B0* pLast;             // 0x08
    Component_14054E0B0* pEnd;              // 0x10

    void push_back(const Component_14054E0B0& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_14054E0B0>>::construct(*reinterpret_cast<std::allocator<Component_14054E0B0>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_14054E0B0>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14054E0B0 : entt::basic_sparse_set<entt::entity>
{
    Instances_14054E0B0 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14054E0B0& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14054E0B0;
struct Registry_14054E0B0
{
    Pool_14054E0B0& Assure();   // 0x000000014051E9A0
};

struct Entry_14054E0B0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14054E0B0
{
    void* pUnk00;                           // 0x00
    Registry_14054E0B0* pRegistry;          // 0x08
    Entry_14054E0B0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14054E0B0* End() const { return pEntries + nEntries; }
};

struct Span_14054E0B0
{
    Entry_14054E0B0* pData;
    unsigned long long nSize;
    Entry_14054E0B0* begin() const { return pData; }
    Entry_14054E0B0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14054E0B0* Circular(Entry_14054E0B0* pBegin, Entry_14054E0B0* pEnd, Entry_14054E0B0* pHint, int nKey, const Table_14054E0B0* pTable)
{
    Entry_14054E0B0* p = pHint;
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
struct Visit_14054E0B0
{
    Table_14054E0B0* pTable;                // 0x00
    Entry_14054E0B0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14054E0B0& tComponent) const
    {
        Table_14054E0B0* p = pTable;
        const Span_14054E0B0& t = reinterpret_cast<const Span_14054E0B0&>(p->pEntries);
        Entry_14054E0B0* const pHint = *ppHint;
        Entry_14054E0B0* const pFirst = t.begin();
        Entry_14054E0B0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14054E0B0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14054E0B0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014054E0B0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14054E0B0>::each<Visit_14054E0B0>(Visit_14054E0B0) const;
