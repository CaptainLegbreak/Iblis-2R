// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14054F720
{
    alignas(8) char aData[0x88];

    Component_14054F720(const Component_14054F720& t);
};

// A vector's way to copy a component into place (its allocator argument is never read), and its growth.
template<> template<> void std::_Default_allocator_traits<std::allocator<Component_14054F720>>::construct<Component_14054F720, const Component_14054F720&>(std::allocator<Component_14054F720>& tAllocator, Component_14054F720* const pWhere, const Component_14054F720& tValue);   // 0x00000001405593D0
// iblis: differs the standard library's own name for it
template<> template<> Component_14054F720* std::vector<Component_14054F720>::_Emplace_reallocate<const Component_14054F720&>(Component_14054F720* const pWhere, const Component_14054F720& tValue);   // 0x0000000140559570

struct Instances_14054F720
{
    Component_14054F720* pFirst;            // 0x00
    Component_14054F720* pLast;             // 0x08
    Component_14054F720* pEnd;              // 0x10

    void push_back(const Component_14054F720& tValue)
    {
        if (pLast != pEnd)
        {
            std::_Default_allocator_traits<std::allocator<Component_14054F720>>::construct(*reinterpret_cast<std::allocator<Component_14054F720>*>((char*)this - 0x38), pLast, tValue);
            ++pLast;
        }
        else
            reinterpret_cast<std::vector<Component_14054F720>*>(this)->push_back(tValue);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14054F720 : entt::basic_sparse_set<entt::entity>
{
    Instances_14054F720 tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14054F720& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14054F720;
struct Registry_14054F720
{
    Pool_14054F720& Assure();   // 0x00000001405214D0
};

struct Entry_14054F720
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14054F720
{
    void* pUnk00;                           // 0x00
    Registry_14054F720* pRegistry;          // 0x08
    Entry_14054F720* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14054F720* End() const { return pEntries + nEntries; }
};

struct Span_14054F720
{
    Entry_14054F720* pData;
    unsigned long long nSize;
    Entry_14054F720* begin() const { return pData; }
    Entry_14054F720* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14054F720* Circular(Entry_14054F720* pBegin, Entry_14054F720* pEnd, Entry_14054F720* pHint, int nKey, const Table_14054F720* pTable)
{
    Entry_14054F720* p = pHint;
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
struct Visit_14054F720
{
    Table_14054F720* pTable;                // 0x00
    Entry_14054F720** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14054F720& tComponent) const
    {
        Table_14054F720* p = pTable;
        const Span_14054F720& t = reinterpret_cast<const Span_14054F720&>(p->pEntries);
        Entry_14054F720* const pHint = *ppHint;
        Entry_14054F720* const pFirst = t.begin();
        Entry_14054F720* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14054F720* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14054F720&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014054F720
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14054F720>::each<Visit_14054F720>(Visit_14054F720) const;
