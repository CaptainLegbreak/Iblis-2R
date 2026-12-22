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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140548BD0;
struct StringView_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pString, const StringView_140548BD0* pSource);   // 0x0000000140548BD0

// A string with a 48-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1401B0520
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
    char aBuffer[0x30];                 // 0x18

    Inner_1401B0520(const Inner_1401B0520& tOther) { sub_0000000140548BD0((String_140548BD0*)this, (const StringView_140548BD0*)&tOther); }
    Inner_1401B0520(Inner_1401B0520&& tOther);   // 0x00000001401B0520
    ~Inner_1401B0520()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector3_1406FAE30 { float x, y, z; };

struct Component_1406FAE30
{
    Inner_1401B0520 tName;                  // 0x00
    Vector3_1406FAE30 tValue48;             // 0x48
    Vector3_1406FAE30 tValue54;             // 0x54
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> Component_1406FAE30* std::vector<Component_1406FAE30>::_Emplace_reallocate<Component_1406FAE30>(Component_1406FAE30* const pWhere, Component_1406FAE30&& tValue);   // 0x00000001406FC040

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406FAE30 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406FAE30> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406FAE30& tComponent)
    {
        tInstances.push_back(Component_1406FAE30(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A5280;
struct Registry_1405A5280
{
    Pool_1405A5280& Assure();   // 0x00000001405A5280
};

struct Entry_1406FAE30
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406FAE30
{
    void* pUnk00;                           // 0x00
    Registry_1405A5280* pRegistry;          // 0x08
    Entry_1406FAE30* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406FAE30* End() const { return pEntries + nEntries; }
};

struct Span_1406FAE30
{
    Entry_1406FAE30* pData;
    unsigned long long nSize;
    Entry_1406FAE30* begin() const { return pData; }
    Entry_1406FAE30* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406FAE30* Circular(Entry_1406FAE30* pBegin, Entry_1406FAE30* pEnd, Entry_1406FAE30* pHint, int nKey, const Table_1406FAE30* pTable, const unsigned long long nCount)
{
    Entry_1406FAE30* p = pHint;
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
struct Item_1406FAE30
{
    const Component_1406FAE30& tComponent;  // 0x00
    int nKey;                               // 0x08
};

// What each call of the visitor shares: the table, and where its last search ended.
struct Visit_1406FAE30
{
    Table_1406FAE30* pTable;                // 0x00
    Entry_1406FAE30** ppHint;               // 0x08

    void Visit(const Item_1406FAE30& tItem) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001406FAE30
void Visit_1406FAE30::Visit(const Item_1406FAE30& tItem) const
{
    Table_1406FAE30* p = pTable;
    const Span_1406FAE30& t = reinterpret_cast<const Span_1406FAE30&>(p->pEntries);
    const Component_1406FAE30& tComponent = tItem.tComponent;
    const int nKey = tItem.nKey;
    Entry_1406FAE30* const pHint = *ppHint;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pTable) pNone = 0; else pNone = (void*)(pTable); if (pNone) { _ReadWriteBarrier(); } }

    Entry_1406FAE30* const pEnd = t.end();
    Entry_1406FAE30* pEntry = Circular(t.begin(), pEnd, pHint, nKey, p, t.nSize);
    if (pEntry != pEnd)
    {
        Registry_1405A5280* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_1406FAE30&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
