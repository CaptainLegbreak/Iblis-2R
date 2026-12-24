#include "D2Assert.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0
// iblis: differs the game heap's allocator object, used through its interface
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Array;
void sub_0000000140206C90(Array* self);   // 0x0000000140206C90

struct Array_140270DD0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the storage is not owned

};
struct Table_140270DD0
{
    Array_140270DD0 tRecords;               // 0x00
    char aIndex[0x10];                      // 0x18, a Map_140063F50

    ~Table_140270DD0()
    {
        sub_0000000140063F50((Map_140063F50*)aIndex);
        if (tRecords.nCapacity >= 0)
        {
            void* pMemory = tRecords.pData;
            sub_0000000140B3AC60()->Free(pMemory);
            tRecords.pData = nullptr;
        }
    }
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1420];
    Table_140270DD0* pTable;                // 0x1420
    Array_140270DD0 tPointers;              // 0x1428
    Array_140270DD0 tNumbers;               // 0x1440
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

// Empties one of the data tables' string index: its pointers, the table itself and its numbers.
// 0x0000000140270DD0
void sub_0000000140270DD0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141D259C0[nVersion].pDataTables;
    Array_140270DD0* pArray = &pTables->tPointers;
    
    pArray->nSize = 0;
    unsigned long long nSize = nVersion > 3 ? 1 : 0;
    pArray->nSize = nSize;
    long long nRaw = pArray->nCapacity;
    unsigned long long nCap = nRaw & 0x7FFFFFFFFFFFFFFFull;
    if (nSize < nCap && pArray->nCapacity >= 0)
    {
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pArray->pData = nullptr;
        pArray->nCapacity &= static_cast<long long>(0x8000000000000000ull);
    }
    if (Table_140270DD0* pTable = pTables->pTable)
    {
        sub_000000014075F1C0();
        pTable->~Table_140270DD0();
        reinterpret_cast<IAllocator_415AEB00*>(g_0000000141C1BEE0)->Free(pTable);
    }
    pTables->pTable = nullptr;
    pTables->tNumbers.nSize = 0;
    sub_0000000140206C90((Array*)&pTables->tNumbers);
}
