// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_140851C10
{
    alignas(8) char aData[0x290];

    Component_140851C10(const Component_140851C10& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_140851C10>>::construct<Component_140851C10, const Component_140851C10&>(std::allocator<Component_140851C10>& tAllocator, Component_140851C10* const pWhere, const Component_140851C10& tValue);   // 0x00000001408540B0
// iblis: differs the standard library's own name for it
template<> template<> Component_140851C10* std::vector<Component_140851C10>::_Emplace_reallocate<const Component_140851C10&>(Component_140851C10* const pWhere, const Component_140851C10& tValue);   // 0x0000000140857A70

struct Instances_140851C10
{
    Component_140851C10* pFirst;            // 0x00
    Component_140851C10* pLast;             // 0x08
    Component_140851C10* pEnd;              // 0x10

    void push_back(const Component_140851C10& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_140851C10>>::construct(*reinterpret_cast<std::allocator<Component_140851C10>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_140851C10>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140851C10 : entt::basic_sparse_set<entt::entity>
{
    Instances_140851C10 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140851C10& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140537A00;
struct Registry_140537A00
{
    Pool_140537A00& Assure();   // 0x0000000140537A00
};

struct Entry_140851C10
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140851C10
{
    void* pUnk00;                           // 0x00
    Registry_140537A00* pRegistry;          // 0x08
    Entry_140851C10* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140851C10* End() const { return pEntries + nEntries; }
};

struct Span_140851C10
{
    Entry_140851C10* pData;
    unsigned long long nSize;
    Entry_140851C10* begin() const { return pData; }
    Entry_140851C10* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140851C10* Circular(Entry_140851C10* pBegin, Entry_140851C10* pEnd, Entry_140851C10* pHint, int nKey, const Table_140851C10* pTable)
{
    Entry_140851C10* p = pHint;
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
struct Visit_140851C10
{
    Table_140851C10* pTable;                // 0x00
    Entry_140851C10** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_140851C10& tComponent) const
    {
        Table_140851C10* p = pTable;
        const Span_140851C10& t = reinterpret_cast<const Span_140851C10&>(p->pEntries);
        Entry_140851C10* const pHint = *ppHint;
        Entry_140851C10* const pFirst = t.begin();
        Entry_140851C10* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140537A00* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_140851C10&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140851C10
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140851C10>::each<Visit_140851C10>(Visit_140851C10) const;
