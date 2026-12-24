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

struct Text_140850B10;
struct View_140850B10;
Text_140850B10* sub_00000001401F2B60(Text_140850B10* pString, const View_140850B10* pSource);   // 0x00000001401F2B60
// iblis: differs the string goes by this function's own name for it
struct Inner_1404B0A80
{
    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct String_140850B10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is not on the heap
    char aBuffer[0x40];                     // 0x18

    __forceinline String_140850B10(const String_140850B10& t) { sub_00000001401F2B60(reinterpret_cast<Text_140850B10*>(this), reinterpret_cast<const View_140850B10*>(&t)); }
    __forceinline String_140850B10(String_140850B10&& t) { new (this) Inner_1404B0A80(reinterpret_cast<Inner_1404B0A80&&>(t)); }
    __forceinline ~String_140850B10()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Component_140850B10
{
    String_140850B10 tName;                 // 0x00

    Component_140850B10(const Component_140850B10& t) = default;
    Component_140850B10(Component_140850B10&& t) = default;
    Component_140850B10& operator=(Component_140850B10&& t);
};

template<> template<> Component_140850B10* std::vector<Component_140850B10>::_Emplace_reallocate<Component_140850B10>(Component_140850B10* const pWhere, Component_140850B10&& tValue);   // 0x000000014084E050

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140850B10 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140850B10> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_140850B10& tComponent)
    {
        tInstances.push_back(Component_140850B10(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405377F0;
struct Registry_1405377F0
{
    Pool_1405377F0& Assure();   // 0x00000001405377F0
};

struct Entry_140850B10
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140850B10
{
    void* pUnk00;                           // 0x00
    Registry_1405377F0* pRegistry;          // 0x08
    Entry_140850B10* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140850B10* End() const { return pEntries + nEntries; }
};

struct Span_140850B10
{
    Entry_140850B10* pData;
    unsigned long long nSize;
    Entry_140850B10* begin() const { return pData; }
    Entry_140850B10* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140850B10* Circular(Entry_140850B10* pBegin, Entry_140850B10* pEnd, Entry_140850B10* pHint, int nKey, const Table_140850B10* pTable)
{
    Entry_140850B10* p = pHint;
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
struct Visit_140850B10
{
    Table_140850B10* pTable;                // 0x00
    Entry_140850B10** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_140850B10& tComponent) const
    {
        Table_140850B10* p = pTable;
        const Span_140850B10& t = reinterpret_cast<const Span_140850B10&>(p->pEntries);
        Entry_140850B10* const pHint = *ppHint;
        Entry_140850B10* const pFirst = t.begin();
        Entry_140850B10* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405377F0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_140850B10&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x0000000140850B10
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_140850B10>::each<Visit_140850B10>(Visit_140850B10) const;
