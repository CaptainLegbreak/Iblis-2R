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

struct Array_1404CA380;
void sub_00000001404CA380(Array_1404CA380* pArray);   // 0x00000001404CA380
struct Object_1405A2AF0;
void sub_00000001405A2AF0(Object_1405A2AF0* self);   // 0x00000001405A2AF0
struct Record_1405B7150;
void sub_00000001405B7150(Record_1405B7150* pBegin, Record_1405B7150* pEnd);   // 0x00000001405B7150
struct Array_1405A3180;
Array_1405A3180* sub_00000001405A2830(Array_1405A3180* pThis, Array_1405A3180* pOther);   // 0x00000001405A2830

struct List_14060B8C0
{
    void* aData[3];                         // 0x00
    ~List_14060B8C0() { sub_00000001404CA380(reinterpret_cast<Array_1404CA380*>(this)); }
};

struct Entry_1405A2830
{
    void* aObject[0x24];                    // 0x000
    bool bFlag;                             // 0x120
    ~Entry_1405A2830() { sub_00000001405A2AF0(reinterpret_cast<Object_1405A2AF0*>(this)); }
};

struct Record_14060B8C0 { char aData[0xC0]; };

struct SmallArray_14060B8C0
{
    Record_14060B8C0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative while the storage is inline)
    void* pUnknown18;                       // 0x18
    char aInline[0x300];                    // 0x20

    ~SmallArray_14060B8C0()
    {
        sub_00000001405B7150(reinterpret_cast<Record_1405B7150*>(pData), reinterpret_cast<Record_1405B7150*>(pData + nSize));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Component_14060B8C0
{
    List_14060B8C0 tList;                   // 0x000
    Entry_1405A2830 tFirst;                 // 0x018
    Entry_1405A2830 tSecond;                // 0x140
    Entry_1405A2830 tThird;                 // 0x268
    SmallArray_14060B8C0 tRecords;          // 0x390

    Component_14060B8C0(const Component_14060B8C0& tOther);   // 0x000000014060BAC0
    Component_14060B8C0(Component_14060B8C0&& tOther) { sub_00000001405A2830(reinterpret_cast<Array_1405A3180*>(this), reinterpret_cast<Array_1405A3180*>(&tOther)); }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> Component_14060B8C0* std::vector<Component_14060B8C0>::_Emplace_reallocate<Component_14060B8C0>(Component_14060B8C0* const pWhere, Component_14060B8C0&& tValue);   // 0x000000014060B450

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14060B8C0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14060B8C0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14060B8C0& tComponent)
    {
        tInstances.push_back(Component_14060B8C0(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405A58B0;
struct Registry_1405A58B0
{
    Pool_1405A58B0& Assure();   // 0x00000001405A58B0
};

struct Entry_14060B8C0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14060B8C0
{
    void* pUnk00;                           // 0x00
    Registry_1405A58B0* pRegistry;          // 0x08
    Entry_14060B8C0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14060B8C0* End() const { return pEntries + nEntries; }
};

struct Span_14060B8C0
{
    Entry_14060B8C0* pData;
    unsigned long long nSize;
    Entry_14060B8C0* begin() const { return pData; }
    Entry_14060B8C0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14060B8C0* Circular(Entry_14060B8C0* pBegin, Entry_14060B8C0* pEnd, Entry_14060B8C0* pHint, int nKey, const Table_14060B8C0* pTable)
{
    Entry_14060B8C0* p = pHint;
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
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

// What each call of the visitor shares: the table, and where its last search ended.
struct Visit_14060B8C0
{
    Table_14060B8C0* pTable;                // 0x00
    Entry_14060B8C0** ppHint;               // 0x08

    void Visit(int nKey, const Component_14060B8C0& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x000000014060B8C0
void Visit_14060B8C0::Visit(int nKey, const Component_14060B8C0& tComponent) const
{
    Table_14060B8C0* p = pTable;
    const Span_14060B8C0& t = reinterpret_cast<const Span_14060B8C0&>(p->pEntries);
    Entry_14060B8C0* const pHint = *ppHint;
    Entry_14060B8C0* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_1405A58B0* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_14060B8C0&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
