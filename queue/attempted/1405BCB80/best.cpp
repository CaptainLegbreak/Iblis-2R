// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1405BCB80
{
    alignas(8) char aData[0x6A0];

    Component_1405BCB80(const Component_1405BCB80& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_1405BCB80>>::construct<Component_1405BCB80, const Component_1405BCB80&>(std::allocator<Component_1405BCB80>& tAllocator, Component_1405BCB80* const pWhere, const Component_1405BCB80& tValue);   // 0x00000001405C6B50
// iblis: differs the standard library's own name for it
template<> template<> Component_1405BCB80* std::vector<Component_1405BCB80>::_Emplace_reallocate<const Component_1405BCB80&>(Component_1405BCB80* const pWhere, const Component_1405BCB80& tValue);   // 0x00000001405C6CC0

struct Instances_1405BCB80
{
    Component_1405BCB80* pFirst;            // 0x00
    Component_1405BCB80* pLast;             // 0x08
    Component_1405BCB80* pEnd;              // 0x10

    void push_back(const Component_1405BCB80& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_1405BCB80>>::construct(*reinterpret_cast<std::allocator<Component_1405BCB80>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_1405BCB80>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BCB80 : entt::basic_sparse_set<entt::entity>
{
    Instances_1405BCB80 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BCB80& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405BCB80;
struct Registry_1405BCB80
{
    Pool_1405BCB80& Assure();   // 0x000000014058D370
};

struct Entry_1405BCB80
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BCB80
{
    void* pUnk00;                           // 0x00
    Registry_1405BCB80* pRegistry;          // 0x08
    Entry_1405BCB80* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BCB80* End() const { return pEntries + nEntries; }
};

struct Span_1405BCB80
{
    Entry_1405BCB80* pData;
    unsigned long long nSize;
    Entry_1405BCB80* begin() const { return pData; }
    Entry_1405BCB80* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BCB80* Circular(Entry_1405BCB80* pBegin, Entry_1405BCB80* pEnd, Entry_1405BCB80* pHint, int nKey, const Table_1405BCB80* pTable)
{
    Entry_1405BCB80* p = pHint;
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
struct Visit_1405BCB80
{
    Table_1405BCB80* pTable;                // 0x00
    Entry_1405BCB80** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1405BCB80& tComponent) const
    {
        Table_1405BCB80* p = pTable;
        const Span_1405BCB80& t = reinterpret_cast<const Span_1405BCB80&>(p->pEntries);
        Entry_1405BCB80* const pHint = *ppHint;
        Entry_1405BCB80* const pFirst = t.begin();
        Entry_1405BCB80* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405BCB80* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BCB80&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BCB80
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405BCB80>::each<Visit_1405BCB80>(Visit_1405BCB80) const;
