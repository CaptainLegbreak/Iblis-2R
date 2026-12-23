#include "D2Assert.h"

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* aSlots10[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array
{
    unsigned* next;                         // 0x00
    unsigned long long size;                // 0x08
    long long capacity;                     // 0x10
};
// Gives back the storage the array does not use (one function for each element type).
void sub_000000014024BFE0(Array* self);   // 0x000000014024BFE0
void sub_000000014024BC00(Array* self);   // 0x000000014024BC00

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240 { unsigned long long nBuckets; void* ppBuckets; };
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240

// The names of a table's records and the map from name to record.
struct LinkTable_140263F00
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    Map_140069240 tMap;                     // 0x18
};

// A table's records and the link table of their names.
struct Table_14023F310
{
    Array tRecords;                         // 0x00
    LinkTable_140263F00* pLinkTable;        // 0x18
};

struct D2DataTablesStrc
{
    Table_14023F310 tTable_0;                   // 0x0
    Table_14023F310 tTable_20;                  // 0x20
    Table_14023F310 tTable_40;                  // 0x40
    Table_14023F310 tTable_60;                  // 0x60
    Table_14023F310 tTable_80;                  // 0x80
    Table_14023F310 tTable_A0;                  // 0xA0
    Table_14023F310 tTable_C0;                  // 0xC0
    Table_14023F310 tTable_E0;                  // 0xE0
    char unk0x100[0x18];
    Table_14023F310 tTable_118;                 // 0x118
    char unk0x138[0x30];
    Table_14023F310 tTable_168;                 // 0x168
    char unk0x188[0x18];
    Table_14023F310 tTable_1A0;                 // 0x1A0
    char unk0x1C0[0x18];
    Table_14023F310 tTable_1D8;                 // 0x1D8
    Table_14023F310 tTable_1F8;                 // 0x1F8
    Table_14023F310 tTable_218;                 // 0x218
    Table_14023F310 tTable_238;                 // 0x238
    char unk0x258[0xB30];
    Table_14023F310 tTable_D88;                 // 0xD88
    char unk0xDA8[0x248];
    Table_14023F310 tTable_FF0;                 // 0xFF0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline void FreeMemory(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

// A plain array of ints whose spare storage is given back in place (the call is inlined for this element type).
struct IntArray_14023F310
{
    unsigned* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};
__forceinline void Shrink(IntArray_14023F310* self)
{
    if (self->nSize < (static_cast<unsigned long long>(self->nCapacity) & 0x7fffffffffffffffull) && self->nCapacity >= 0)
    {
        unsigned long long nCount = self->nSize;
        if (nCount)
        {
            IAllocator_415AEB00* a = sub_0000000140BB4BD0();
            unsigned* pNew = static_cast<unsigned*>(a->pVtbl->Alloc(a, nCount * 4, 16));
            unsigned* pOut = pNew;
            for (unsigned* p = self->pData, *pEnd = p + self->nSize; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (self->nCapacity >= 0)
                FreeMemory(self->pData);
            self->pData = pNew;
            self->nCapacity = self->nSize & 0x7fffffffffffffffull;
        }
        else
        {
            if (self->nCapacity >= 0)
            {
                void* pOld = self->pData;
                FreeMemory(pOld);
            }
            self->pData = nullptr;
            self->nCapacity &= static_cast<long long>(0x8000000000000000ull);
        }
    }
}

inline void FreeLinkTable(LinkTable_140263F00* pLinkTable)
{
    if (pLinkTable)
    {
        sub_00000001407D0100();
        sub_0000000140069240(&pLinkTable->tMap);
        if (!pLinkTable->bNotOwned)
        {
            FreeMemory(pLinkTable->pData);
            pLinkTable->pData = nullptr;
        }
        g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100, pLinkTable);
    }
}

// Unloads more of the version's data tables: empties each record array, gives its storage back and frees its link table.
// 0x000000014023F310
void sub_000000014023F310(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    pDataTables->tTable_E0.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_E0.tRecords);
    FreeLinkTable(pDataTables->tTable_E0.pLinkTable);
    pDataTables->tTable_218.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_218.tRecords);
    FreeLinkTable(pDataTables->tTable_218.pLinkTable);
    pDataTables->tTable_0.tRecords.size = 0;
    Shrink(reinterpret_cast<IntArray_14023F310*>(&pDataTables->tTable_0.tRecords));
    FreeLinkTable(pDataTables->tTable_0.pLinkTable);
    pDataTables->tTable_20.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_20.tRecords);
    FreeLinkTable(pDataTables->tTable_20.pLinkTable);
    pDataTables->tTable_40.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_40.tRecords);
    FreeLinkTable(pDataTables->tTable_40.pLinkTable);
    pDataTables->tTable_60.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_60.tRecords);
    FreeLinkTable(pDataTables->tTable_60.pLinkTable);
    pDataTables->tTable_80.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_80.tRecords);
    FreeLinkTable(pDataTables->tTable_80.pLinkTable);
    pDataTables->tTable_D88.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_D88.tRecords);
    FreeLinkTable(pDataTables->tTable_D88.pLinkTable);
    pDataTables->tTable_A0.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_A0.tRecords);
    FreeLinkTable(pDataTables->tTable_A0.pLinkTable);
    pDataTables->tTable_C0.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_C0.tRecords);
    FreeLinkTable(pDataTables->tTable_C0.pLinkTable);
    pDataTables->tTable_238.tRecords.size = 0;
    sub_000000014024BC00(&pDataTables->tTable_238.tRecords);
    FreeLinkTable(pDataTables->tTable_238.pLinkTable);
    pDataTables->tTable_FF0.tRecords.size = 0;
    sub_000000014024BC00(&pDataTables->tTable_FF0.tRecords);
    FreeLinkTable(pDataTables->tTable_FF0.pLinkTable);
    pDataTables->tTable_118.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_118.tRecords);
    FreeLinkTable(pDataTables->tTable_118.pLinkTable);
    pDataTables->tTable_168.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_168.tRecords);
    FreeLinkTable(pDataTables->tTable_168.pLinkTable);
    pDataTables->tTable_1A0.tRecords.size = 0;
    sub_000000014024BFE0(&pDataTables->tTable_1A0.tRecords);
    FreeLinkTable(pDataTables->tTable_1A0.pLinkTable);
    pDataTables->tTable_1D8.tRecords.size = 0;
    sub_000000014024BC00(&pDataTables->tTable_1D8.tRecords);
    FreeLinkTable(pDataTables->tTable_1D8.pLinkTable);
    pDataTables->tTable_1F8.tRecords.size = 0;
    sub_000000014024BC00(&pDataTables->tTable_1F8.tRecords);
    FreeLinkTable(pDataTables->tTable_1F8.pLinkTable);
}
