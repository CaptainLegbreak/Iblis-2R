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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14054E760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is not on the heap
    char aBuffer[0xA0];                     // 0x18

    String_14054E760() {}
    __forceinline ~String_14054E760()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Handle_14054E760
{
    void* aData[4];

    Handle_14054E760() {}
    ~Handle_14054E760();   // 0x0000000140077120
};

// The component's own move; it stands in a class of its own so that the copy can be named too.
struct Moved_14054E760
{
    Moved_14054E760(Moved_14054E760&& t);   // 0x000000014050EF40
};

struct Component_14054E760
{
    String_14054E760 tName;                 // 0x00
    Handle_14054E760 tHandle;               // 0xB8

    Component_14054E760(const Component_14054E760& t);   // 0x0000000140557090
    __forceinline Component_14054E760(Component_14054E760&& t) { new (this) Moved_14054E760(reinterpret_cast<Moved_14054E760&&>(t)); }
    Component_14054E760& operator=(Component_14054E760&& t);
    __forceinline ~Component_14054E760() {}
};

template<> template<> Component_14054E760* std::vector<Component_14054E760>::_Emplace_reallocate<Component_14054E760>(Component_14054E760* const pWhere, Component_14054E760&& tValue);   // 0x0000000140561740

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14054E760 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14054E760> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14054E760& tComponent)
    {
        tInstances.push_back(Component_14054E760(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140534FA0;
struct Registry_140534FA0
{
    Pool_140534FA0& Assure();   // 0x0000000140534FA0
};

struct Entry_14054E760
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14054E760
{
    void* pUnk00;                           // 0x00
    Registry_140534FA0* pRegistry;          // 0x08
    Entry_14054E760* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14054E760* End() const { return pEntries + nEntries; }
};

struct Span_14054E760
{
    Entry_14054E760* pData;
    unsigned long long nSize;
    Entry_14054E760* begin() const { return pData; }
    Entry_14054E760* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14054E760* Circular(Entry_14054E760* pBegin, Entry_14054E760* pEnd, Entry_14054E760* pHint, int nKey, const Table_14054E760* pTable)
{
    Entry_14054E760* p = pHint;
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
struct Visit_14054E760
{
    Table_14054E760* pTable;                // 0x00
    Entry_14054E760** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14054E760& tComponent) const
    {
        Table_14054E760* p = pTable;
        const Span_14054E760& t = reinterpret_cast<const Span_14054E760&>(p->pEntries);
        Entry_14054E760* const pHint = *ppHint;
        Entry_14054E760* const pFirst = t.begin();
        Entry_14054E760* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140534FA0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14054E760&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014054E760
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14054E760>::each<Visit_14054E760>(Visit_14054E760) const;
