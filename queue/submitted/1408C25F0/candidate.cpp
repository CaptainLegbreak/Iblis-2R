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

struct Text_1408C25F0;
struct View_1408C25F0;
Text_1408C25F0* sub_0000000140111C30(Text_1408C25F0* pString, const View_1408C25F0* pSource);   // 0x0000000140111C30
// iblis: differs the string goes by this function's own name for it

struct String_1408C25F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: the text is not on the heap
    char aBuffer[0xa0];                     // 0x18

    __forceinline String_1408C25F0(const String_1408C25F0& t) { sub_0000000140111C30(reinterpret_cast<Text_1408C25F0*>(this), reinterpret_cast<const View_1408C25F0*>(&t)); }
    String_1408C25F0(String_1408C25F0&& t);
    __forceinline ~String_1408C25F0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Component_1408C25F0
{
    String_1408C25F0 tName;                 // 0x00
    bool bValueB8;                          // 0xB8

    Component_1408C25F0(const Component_1408C25F0& t) = default;
    Component_1408C25F0(Component_1408C25F0&& t) = default;
    Component_1408C25F0& operator=(Component_1408C25F0&& t);
};

template<> void std::vector<Component_1408C25F0>::push_back(Component_1408C25F0&& tValue);   // 0x00000001408C16D0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1408C25F0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1408C25F0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1408C25F0& tComponent)
    {
        tInstances.push_back(Component_1408C25F0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140592A40;
struct Registry_140592A40
{
    Pool_140592A40& Assure();   // 0x0000000140592A40
};

struct Entry_1408C25F0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C25F0
{
    void* pUnk00;                           // 0x00
    Registry_140592A40* pRegistry;          // 0x08
    Entry_1408C25F0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C25F0* End() const { return pEntries + nEntries; }
};

struct Span_1408C25F0
{
    Entry_1408C25F0* pData;
    unsigned long long nSize;
    Entry_1408C25F0* begin() const { return pData; }
    Entry_1408C25F0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C25F0* Circular(Entry_1408C25F0* pBegin, Entry_1408C25F0* pEnd, Entry_1408C25F0* pHint, int nKey, const Table_1408C25F0* pTable)
{
    Entry_1408C25F0* p = pHint;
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
struct Visit_1408C25F0
{
    Table_1408C25F0* pTable;                // 0x00
    Entry_1408C25F0** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1408C25F0& tComponent) const
    {
        Table_1408C25F0* p = pTable;
        const Span_1408C25F0& t = reinterpret_cast<const Span_1408C25F0&>(p->pEntries);
        Entry_1408C25F0* const pHint = *ppHint;
        Entry_1408C25F0* const pFirst = t.begin();
        Entry_1408C25F0* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_140592A40* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1408C25F0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001408C25F0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408C25F0>::each<Visit_1408C25F0>(Visit_1408C25F0) const;
