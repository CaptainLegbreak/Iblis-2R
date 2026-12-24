// Clears the table: marks every bucket empty (-1) and drops the reference held by every entry.

#include <intrin.h>

struct Shared_140AB98C0
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;   // 0x08
};

struct Entry_140AB98C0
{
    void* unk0x00;
    void* unk0x08;
    Shared_140AB98C0* pShared;   // 0x10
};

struct Table_140AB98C0
{
    int* pBuckets;               // 0x00
    Entry_140AB98C0* pEntries;   // 0x08
    unsigned char pad10[0x10];
    unsigned int nBuckets;       // 0x20
    unsigned int nEntries;       // 0x24
};

// 0x0000000140AB98C0
void sub_0000000140AB98C0(Table_140AB98C0* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned int i = 0; i < pTable->nBuckets; ++i)
            pTable->pBuckets[i] = -1;
    }
    for (unsigned int i = 0; i < pTable->nEntries; ++i)
    {
        Shared_140AB98C0* pShared = pTable->pEntries[i].pShared;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
            pShared->Destroy();
    }
    pTable->nEntries = 0;
}
