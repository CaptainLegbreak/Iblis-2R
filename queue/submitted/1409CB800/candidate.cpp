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

struct Table_1409CB800
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    Slot_1409CB800* pSlots = nullptr;            // 0x08
    unsigned int nSlots = 0;                 // 0x10
    Range_1409CB800* pRanges = nullptr;          // 0x18
    unsigned int nRanges = 0;                // 0x20
};

// Lays several objects out in one block of memory: first their places, then the memory, then the objects.
struct Layout_1409CB800
{
    IAllocator_415AEB00* pAllocator;
    unsigned long long nSize;
    char* pMemory;

    explicit Layout_1409CB800(IAllocator_415AEB00* p) : pAllocator(p), nSize(0), pMemory(nullptr) {}
    template <class T> unsigned long long Add(unsigned long long nCount)
    {
        const unsigned long long nAt = (nSize + alignof(T) - 1) & ~(unsigned long long)(alignof(T) - 1);
        nSize = nAt + nCount * sizeof(T);
        return nAt;
    }
    void Allocate() { pMemory = (char*)pAllocator->Allocate(nSize, 16); }
    // Starts the objects of an array at their place
    template <class T> T* Get(unsigned long long nAt, unsigned long long nCount)
    {
        T* p = (T*)(pMemory + nAt);
        for (unsigned long long i = 0; i < nCount; ++i)
            new (&p[i]) T;
        return p;
    }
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
    Layout_1409CB800 tLayout(pAllocator);
    const unsigned long long nTableAt = tLayout.Add<Table_1409CB800>(1);
    const unsigned long long nSlotsAt = tLayout.Add<Slot_1409CB800>(nSlots);
    const unsigned long long nRangesAt = tLayout.Add<Range_1409CB800>(pDesc->nEntries);
    tLayout.Allocate();
    Table_1409CB800* pTable = new (tLayout.pMemory + nTableAt) Table_1409CB800();
    pTable->pSlots = tLayout.Get<Slot_1409CB800>(nSlotsAt, nSlots);
    pTable->nSlots = nSlots;
    pTable->nRanges = pDesc->nEntries;
    pTable->pRanges = tLayout.Get<Range_1409CB800>(nRangesAt, pDesc->nEntries);
    for (unsigned int i = 0; i < pTable->nSlots; ++i)
        pTable->pSlots[i].pObject = nullptr;
    unsigned int nFirst = 0;
    for (unsigned int i = 0; i < pDesc->nEntries; ++i)
    {
        const Entry_1409CB800* pEntry = &pDesc->pEntries[i];
        pTable->pRanges[i].nFirst = nFirst;
        pTable->pRanges[i].nCount = pEntry->nSlots;
        nFirst += pEntry->nSlots;
    }
    *ppTable = pTable;
    return Error_1409D5910(0);
}
