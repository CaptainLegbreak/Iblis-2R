// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405BC940
{
    alignas(8) char aData[0x28];

    Component_1405BC940(const Component_1405BC940& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_1405BC940>>::construct<Component_1405BC940, const Component_1405BC940&>(std::allocator<Component_1405BC940>& tAllocator, Component_1405BC940* const pWhere, const Component_1405BC940& tValue);   // 0x00000001405C6900
// iblis: differs the standard library's own name for it
template<> template<> Component_1405BC940* std::vector<Component_1405BC940>::_Emplace_reallocate<const Component_1405BC940&>(Component_1405BC940* const pWhere, const Component_1405BC940& tValue);   // 0x00000001405C69E0

struct Instances_1405BC940
{
    Component_1405BC940* pFirst;            // 0x00
    Component_1405BC940* pLast;             // 0x08
    Component_1405BC940* pEnd;              // 0x10

    void push_back(const Component_1405BC940& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_1405BC940>>::construct(*reinterpret_cast<std::allocator<Component_1405BC940>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_1405BC940>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BC940 : entt::basic_sparse_set<entt::entity>
{
    Instances_1405BC940 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BC940& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140593130;
struct Registry_140593130
{
    Pool_140593130& Assure();   // 0x0000000140593130
};

struct Entry_1405BC940
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BC940
{
    void* pUnk00;                           // 0x00
    Registry_140593130* pRegistry;          // 0x08
    Entry_1405BC940* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BC940* End() const { return pEntries + nEntries; }
};

struct Span_1405BC940
{
    Entry_1405BC940* pData;
    unsigned long long nSize;
    Entry_1405BC940* begin() const { return pData; }
    Entry_1405BC940* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BC940* Circular(Entry_1405BC940* pBegin, Entry_1405BC940* pEnd, Entry_1405BC940* pHint, int nKey, const Table_1405BC940* pTable)
{
    Entry_1405BC940* p = pHint;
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
struct Visit_1405BC940
{
    Table_1405BC940* pTable;                // 0x00
    Entry_1405BC940** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1405BC940& tComponent) const
    {
        Table_1405BC940* p = pTable;
        const Span_1405BC940& t = reinterpret_cast<const Span_1405BC940&>(p->pEntries);
        Entry_1405BC940* const pHint = *ppHint;
        Entry_1405BC940* const pFirst = t.begin();
        Entry_1405BC940* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140593130* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BC940&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BC940
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405BC940>::each<Visit_1405BC940>(Visit_1405BC940) const;
