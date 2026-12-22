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

struct Text_1408C2010;
struct View_1408C2010;
Text_1408C2010* sub_0000000140237810(Text_1408C2010* pString, const View_1408C2010* pSource);   // 0x0000000140237810
// iblis: differs the string goes by this function's own name for it
struct Inner_14051EDB0
{
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct String_1408C2010
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is not on the heap
    char aBuffer[0x40];                     // 0x18

    __forceinline String_1408C2010(const String_1408C2010& t) { sub_0000000140237810(reinterpret_cast<Text_1408C2010*>(this), reinterpret_cast<const View_1408C2010*>(&t)); }
    __forceinline String_1408C2010(String_1408C2010&& t) { new (this) Inner_14051EDB0(reinterpret_cast<Inner_14051EDB0&&>(t)); }
    __forceinline ~String_1408C2010()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Component_1408C2010
{
    String_1408C2010 tName;                 // 0x00

    Component_1408C2010(const Component_1408C2010& t) = default;
    Component_1408C2010(Component_1408C2010&& t) = default;
    Component_1408C2010& operator=(Component_1408C2010&& t);
};

template<> template<> Component_1408C2010* std::vector<Component_1408C2010>::_Emplace_reallocate<Component_1408C2010>(Component_1408C2010* const pWhere, Component_1408C2010&& tValue);   // 0x00000001408BF550

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1408C2010 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1408C2010> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1408C2010& tComponent)
    {
        tInstances.push_back(Component_1408C2010(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A6120;
struct Registry_1405A6120
{
    Pool_1405A6120& Assure();   // 0x00000001405A6120
};

struct Entry_1408C2010
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C2010
{
    void* pUnk00;                           // 0x00
    Registry_1405A6120* pRegistry;          // 0x08
    Entry_1408C2010* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C2010* End() const { return pEntries + nEntries; }
};

struct Span_1408C2010
{
    Entry_1408C2010* pData;
    unsigned long long nSize;
    Entry_1408C2010* begin() const { return pData; }
    Entry_1408C2010* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C2010* Circular(Entry_1408C2010* pBegin, Entry_1408C2010* pEnd, Entry_1408C2010* pHint, int nKey, const Table_1408C2010* pTable)
{
    Entry_1408C2010* p = pHint;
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
struct Visit_1408C2010
{
    Table_1408C2010* pTable;                // 0x00
    Entry_1408C2010** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1408C2010& tComponent) const
    {
        Table_1408C2010* p = pTable;
        const Span_1408C2010& t = reinterpret_cast<const Span_1408C2010&>(p->pEntries);
        Entry_1408C2010* const pHint = *ppHint;
        Entry_1408C2010* const pFirst = t.begin();
        Entry_1408C2010* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405A6120* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1408C2010&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001408C2010
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408C2010>::each<Visit_1408C2010>(Visit_1408C2010) const;
