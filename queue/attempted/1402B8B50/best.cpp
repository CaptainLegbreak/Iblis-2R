#include "D2Assert.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern char g_0000000141D0B100[];   // 0x0000000141D0B100
// iblis: differs the game heap's allocator object, used through its interface
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Array;
void sub_000000014024BFE0(Array* self);   // 0x000000014024BFE0

struct Array_1402B8B50
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the storage is not owned

};
struct Table_1402B8B50
{
    Array_1402B8B50 tRecords;               // 0x00
    char aIndex[0x10];                      // 0x18, a Map_140069240

    ~Table_1402B8B50()
    {
        sub_0000000140069240((Map_140069240*)aIndex);
        if (tRecords.nCapacity >= 0)
        {
            void* pMemory = tRecords.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            tRecords.pData = nullptr;
        }
    }
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1420];
    Table_1402B8B50* pTable;                // 0x1420
    Array_1402B8B50 tPointers;              // 0x1428
    Array_1402B8B50 tNumbers;               // 0x1440
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// Empties one of the data tables' string index: its pointers, the table itself and its numbers.
// 0x00000001402B8B50
void sub_00000001402B8B50(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141E14C40[nVersion].pDataTables;
    Array_1402B8B50* pArray = &pTables->tPointers;
    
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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pArray->pData = nullptr;
        pArray->nCapacity &= static_cast<long long>(0x8000000000000000ull);
    }
    if (Table_1402B8B50* pTable = pTables->pTable)
    {
        sub_00000001407D0100();
        pTable->~Table_1402B8B50();
        reinterpret_cast<IAllocator_415AEB00*>(g_0000000141D0B100)->Free(pTable);
    }
    pTables->pTable = nullptr;
    pTables->tNumbers.nSize = 0;
    sub_000000014024BFE0((Array*)&pTables->tNumbers);
}
