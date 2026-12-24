// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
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

struct String_1404DA380;
struct StringView_1404DA380;
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380

// A string with a 48-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140172BD0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x30];                 // 0x18

    Inner_140172BD0(const Inner_140172BD0& tOther) { sub_00000001404DA380((String_1404DA380*)this, (const StringView_1404DA380*)&tOther); }
    Inner_140172BD0(Inner_140172BD0&& tOther);   // 0x0000000140172BD0
    ~Inner_140172BD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector3_14068B200 { float x, y, z; };

struct Component_14068B200
{
    Inner_140172BD0 tName;                  // 0x00
    Vector3_14068B200 tValue48;             // 0x48
    Vector3_14068B200 tValue54;             // 0x54
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
template<> template<> Component_14068B200* std::vector<Component_14068B200>::_Emplace_reallocate<Component_14068B200>(Component_14068B200* const pWhere, Component_14068B200&& tValue);   // 0x000000014068C410

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068B200 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068B200> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068B200& tComponent)
    {
        tInstances.push_back(Component_14068B200(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140536950;
struct Registry_140536950
{
    Pool_140536950& Assure();   // 0x0000000140536950
};

struct Entry_14068B200
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068B200
{
    void* pUnk00;                           // 0x00
    Registry_140536950* pRegistry;          // 0x08
    Entry_14068B200* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068B200* End() const { return pEntries + nEntries; }
};

struct Span_14068B200
{
    Entry_14068B200* pData;
    unsigned long long nSize;
    Entry_14068B200* begin() const { return pData; }
    Entry_14068B200* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068B200* Circular(Entry_14068B200* pBegin, Entry_14068B200* pEnd, Entry_14068B200* pHint, int nKey, const Table_14068B200* pTable, const unsigned long long nCount)
{
    Entry_14068B200* p = pHint;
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
            { const unsigned long long n = pTable->nEntries; _ReadWriteBarrier(); return pTable->pEntries + n; }
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// A component and the key of the entity it is for.
struct Item_14068B200
{
    const Component_14068B200& tComponent;  // 0x00
    int nKey;                               // 0x08
};

// What each call of the visitor shares: the table, and where its last search ended.
struct Visit_14068B200
{
    Table_14068B200* pTable;                // 0x00
    Entry_14068B200** ppHint;               // 0x08

    void Visit(const Item_14068B200& tItem) const;
};

// Gives the component to the entity the key stands for.
// 0x000000014068B200
void Visit_14068B200::Visit(const Item_14068B200& tItem) const
{
    Table_14068B200* p = pTable;
    const Span_14068B200& t = reinterpret_cast<const Span_14068B200&>(p->pEntries);
    const Component_14068B200& tComponent = tItem.tComponent;
    const int nKey = tItem.nKey;
    Entry_14068B200* const pHint = *ppHint;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pTable) pNone = 0; else pNone = (void*)(pTable); if (pNone) { _ReadWriteBarrier(); } }

    Entry_14068B200* const pEnd = t.end();
    Entry_14068B200* pEntry = Circular(t.begin(), pEnd, pHint, nKey, p, t.nSize);
    if (pEntry != pEnd)
    {
        Registry_140536950* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_14068B200&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
