// Makes a table object in one block: a header with the next id, one empty slot for each slot of every entry, and for
// each entry the range of slots it owns.
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

struct Entry_140A3E4F0
{
    char pad00[0x0C];
    unsigned int nSlots;                    // 0x0C
};

struct TableDesc_140A3E4F0
{
    unsigned int nEntries;                  // 0x00
    const Entry_140A3E4F0* pEntries;        // 0x08
};

struct Slot_140A3E4F0
{
    void* pObject;                          // 0x00
    void* p08;                              // 0x08
};

struct Range_140A3E4F0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

template <class T> struct Span_140A3E4F0
{
    T* pData = nullptr;
    unsigned int nCount = 0;
};

struct Table_140A3E4F0
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    Span_140A3E4F0<Slot_140A3E4F0> tSlots;  // 0x08
    Span_140A3E4F0<Range_140A3E4F0> tRanges;   // 0x18
};

struct Device_140A3E4F0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010

    Error_140A48600 sub_0000000140A3E4F0(const TableDesc_140A3E4F0* pDesc, Table_140A3E4F0** ppTable);
};

// 0x0000000140A3E4F0
Error_140A48600 Device_140A3E4F0::sub_0000000140A3E4F0(const TableDesc_140A3E4F0* pDesc, Table_140A3E4F0** ppTable)
{
    const unsigned int nEntries = pDesc->nEntries;
    unsigned int nSlots = 0;
    for (unsigned int i = 0; i < nEntries; ++i)
        nSlots += pDesc->pEntries[i].nSlots;
    const unsigned long long nRanges = (sizeof(Table_140A3E4F0) + nSlots * sizeof(Slot_140A3E4F0) + 3) & ~3ull;
    Table_140A3E4F0* pTable = new (pAllocator->Allocate(nRanges + nEntries * sizeof(Range_140A3E4F0), 16)) Table_140A3E4F0();
    pTable->tSlots.pData = (Slot_140A3E4F0*)(pTable + 1);
    pTable->tSlots.nCount = nSlots;
    pTable->tRanges.nCount = pDesc->nEntries;
    pTable->tRanges.pData = (Range_140A3E4F0*)((char*)pTable + nRanges);
    for (unsigned int i = 0; i < pTable->tSlots.nCount; ++i)
        pTable->tSlots.pData[i].pObject = nullptr;
    unsigned int nFirst = 0;
    for (unsigned int i = 0; i < pDesc->nEntries; ++i)
    {
        const Entry_140A3E4F0* pEntry = &pDesc->pEntries[i];
        pTable->tRanges.pData[i].nFirst = nFirst;
        pTable->tRanges.pData[i].nCount = pEntry->nSlots;
        nFirst += pEntry->nSlots;
    }
    *ppTable = pTable;
    return Error_140A48600(0);
}
