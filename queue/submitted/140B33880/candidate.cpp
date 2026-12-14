// Clears the table: marks every bucket empty (-1) and drops the reference held by every entry.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140B33880
{
    virtual void Slot0();
    virtual void Destroy();
    long nRefCount;   // 0x08
};

struct Entry_140B33880
{
    void* unk0x00;
    void* unk0x08;
    Shared_140B33880* pShared;   // 0x10
};

struct Table_140B33880
{
    int* pBuckets;               // 0x00
    Entry_140B33880* pEntries;   // 0x08
    unsigned char pad10[0x10];
    unsigned int nBuckets;       // 0x20
    unsigned int nEntries;       // 0x24
};

// 0x0000000140B33880
void sub_0000000140B33880(Table_140B33880* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned int i = 0; i < pTable->nBuckets; ++i)
            pTable->pBuckets[i] = -1;
    }
    for (unsigned int i = 0; i < pTable->nEntries; ++i)
    {
        Shared_140B33880* pShared = pTable->pEntries[i].pShared;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
            pShared->Destroy();
    }
    pTable->nEntries = 0;
}
