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

struct Array_14047DF50;
void sub_000000014047DF50(Array_14047DF50* pArray);   // 0x000000014047DF50
struct Object_1405341C0;
void sub_00000001405341C0(Object_1405341C0* self);   // 0x00000001405341C0
struct Record_140548680;
void sub_0000000140548680(Record_140548680* pBegin, Record_140548680* pEnd);   // 0x0000000140548680
struct Array_140534850;
Array_140534850* sub_0000000140533F00(Array_140534850* pThis, Array_140534850* pOther);   // 0x0000000140533F00

struct List_14059C980
{
    void* aData[3];                         // 0x00
    ~List_14059C980() { sub_000000014047DF50(reinterpret_cast<Array_14047DF50*>(this)); }
};

struct Entry_140533F00
{
    void* aObject[0x24];                    // 0x000
    bool bFlag;                             // 0x120
    ~Entry_140533F00() { sub_00000001405341C0(reinterpret_cast<Object_1405341C0*>(this)); }
};

struct Record_14059C980 { char aData[0xC0]; };

struct SmallArray_14059C980
{
    Record_14059C980* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative while the storage is inline)
    void* pUnknown18;                       // 0x18
    char aInline[0x300];                    // 0x20

    ~SmallArray_14059C980()
    {
        sub_0000000140548680(reinterpret_cast<Record_140548680*>(pData), reinterpret_cast<Record_140548680*>(pData + nSize));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Component_14059C980
{
    List_14059C980 tList;                   // 0x000
    Entry_140533F00 tFirst;                 // 0x018
    Entry_140533F00 tSecond;                // 0x140
    Entry_140533F00 tThird;                 // 0x268
    SmallArray_14059C980 tRecords;          // 0x390

    Component_14059C980(const Component_14059C980& tOther);   // 0x000000014059CB80
    Component_14059C980(Component_14059C980&& tOther) { sub_0000000140533F00(reinterpret_cast<Array_140534850*>(this), reinterpret_cast<Array_140534850*>(&tOther)); }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
template<> template<> Component_14059C980* std::vector<Component_14059C980>::_Emplace_reallocate<Component_14059C980>(Component_14059C980* const pWhere, Component_14059C980&& tValue);   // 0x000000014059C5A0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14059C980 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14059C980> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14059C980& tComponent)
    {
        tInstances.push_back(Component_14059C980(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140536F80;
struct Registry_140536F80
{
    Pool_140536F80& Assure();   // 0x0000000140536F80
};

struct Entry_14059C980
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14059C980
{
    void* pUnk00;                           // 0x00
    Registry_140536F80* pRegistry;          // 0x08
    Entry_14059C980* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14059C980* End() const { return pEntries + nEntries; }
};

struct Span_14059C980
{
    Entry_14059C980* pData;
    unsigned long long nSize;
    Entry_14059C980* begin() const { return pData; }
    Entry_14059C980* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14059C980* Circular(Entry_14059C980* pBegin, Entry_14059C980* pEnd, Entry_14059C980* pHint, int nKey, const Table_14059C980* pTable)
{
    Entry_14059C980* p = pHint;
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
struct Visit_14059C980
{
    Table_14059C980* pTable;                // 0x00
    Entry_14059C980** ppHint;               // 0x08

    void Visit(int nKey, const Component_14059C980& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x000000014059C980
void Visit_14059C980::Visit(int nKey, const Component_14059C980& tComponent) const
{
    Table_14059C980* p = pTable;
    const Span_14059C980& t = reinterpret_cast<const Span_14059C980&>(p->pEntries);
    Entry_14059C980* const pHint = *ppHint;
    Entry_14059C980* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_140536F80* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_14059C980&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
