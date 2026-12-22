// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <new>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1405BD230
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is not on the heap
    char aBuffer[0xA0];                     // 0x18

    String_1405BD230() {}
    __forceinline ~String_1405BD230()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Handle_1405BD230
{
    void* aData[4];

    Handle_1405BD230() {}
    ~Handle_1405BD230();   // 0x0000000140085E30
};

// The component's own move; it stands in a class of its own so that the copy can be named too.
struct Moved_1405BD230
{
    Moved_1405BD230(Moved_1405BD230&& t);   // 0x000000014057D950
};

struct Component_1405BD230
{
    String_1405BD230 tName;                 // 0x00
    Handle_1405BD230 tHandle;               // 0xB8

    Component_1405BD230(const Component_1405BD230& t);   // 0x00000001405C5C40
    __forceinline Component_1405BD230(Component_1405BD230&& t) { new (this) Moved_1405BD230(reinterpret_cast<Moved_1405BD230&&>(t)); }
    Component_1405BD230& operator=(Component_1405BD230&& t);
    __forceinline ~Component_1405BD230() {}
};

template<> template<> Component_1405BD230* std::vector<Component_1405BD230>::_Emplace_reallocate<Component_1405BD230>(Component_1405BD230* const pWhere, Component_1405BD230&& tValue);   // 0x00000001405D02F0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BD230 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405BD230> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BD230& tComponent)
    {
        tInstances.push_back(Component_1405BD230(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A38D0;
struct Registry_1405A38D0
{
    Pool_1405A38D0& Assure();   // 0x00000001405A38D0
};

struct Entry_1405BD230
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BD230
{
    void* pUnk00;                           // 0x00
    Registry_1405A38D0* pRegistry;          // 0x08
    Entry_1405BD230* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BD230* End() const { return pEntries + nEntries; }
};

struct Span_1405BD230
{
    Entry_1405BD230* pData;
    unsigned long long nSize;
    Entry_1405BD230* begin() const { return pData; }
    Entry_1405BD230* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BD230* Circular(Entry_1405BD230* pBegin, Entry_1405BD230* pEnd, Entry_1405BD230* pHint, int nKey, const Table_1405BD230* pTable)
{
    Entry_1405BD230* p = pHint;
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
struct Visit_1405BD230
{
    Table_1405BD230* pTable;                // 0x00
    Entry_1405BD230** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1405BD230& tComponent) const
    {
        Table_1405BD230* p = pTable;
        const Span_1405BD230& t = reinterpret_cast<const Span_1405BD230&>(p->pEntries);
        Entry_1405BD230* const pHint = *ppHint;
        Entry_1405BD230* const pFirst = t.begin();
        Entry_1405BD230* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405A38D0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BD230&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BD230
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405BD230>::each<Visit_1405BD230>(Visit_1405BD230) const;
