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

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

struct Entry_1409CB800
{
    char pad00[0x0C];
    unsigned int nSlots;                    // 0x0C
};

struct TableDesc_1409CB800
{
    unsigned int nEntries;                  // 0x00
    const Entry_1409CB800* pEntries;        // 0x08
};

struct Slot_1409CB800
{
    void* pObject;                          // 0x00
    void* p08;                              // 0x08
};

struct Range_1409CB800
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

template <class T> struct Span_1409CB800
{
    T* pData = nullptr;
    unsigned int nCount = 0;
};

struct Table_1409CB800
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    Span_1409CB800<Slot_1409CB800> tSlots;  // 0x08
    Span_1409CB800<Range_1409CB800> tRanges;   // 0x18
};

struct Device_1409CB800
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010

    Error_1409D5910 sub_00000001409CB800(const TableDesc_1409CB800* pDesc, Table_1409CB800** ppTable);
};

// 0x00000001409CB800
Error_1409D5910 Device_1409CB800::sub_00000001409CB800(const TableDesc_1409CB800* pDesc, Table_1409CB800** ppTable)
{
    const unsigned int nEntries = pDesc->nEntries;
    unsigned int nSlots = 0;
    for (unsigned int i = 0; i < nEntries; ++i)
        nSlots += pDesc->pEntries[i].nSlots;
    const unsigned long long nRanges = (sizeof(Table_1409CB800) + nSlots * sizeof(Slot_1409CB800) + 3) & ~3ull;
    Table_1409CB800* pTable = new (pAllocator->Allocate(nRanges + nEntries * sizeof(Range_1409CB800), 16)) Table_1409CB800();
    pTable->tSlots.pData = (Slot_1409CB800*)(pTable + 1);
    pTable->tSlots.nCount = nSlots;
    pTable->tRanges.nCount = pDesc->nEntries;
    pTable->tRanges.pData = (Range_1409CB800*)((char*)pTable + nRanges);
    for (unsigned int i = 0; i < pTable->tSlots.nCount; ++i)
        pTable->tSlots.pData[i].pObject = nullptr;
    unsigned int nFirst = 0;
    for (unsigned int i = 0; i < pDesc->nEntries; ++i)
    {
        const Entry_1409CB800* pEntry = &pDesc->pEntries[i];
        pTable->tRanges.pData[i].nFirst = nFirst;
        pTable->tRanges.pData[i].nCount = pEntry->nSlots;
        nFirst += pEntry->nSlots;
    }
    *ppTable = pTable;
    return Error_1409D5910(0);
}
