extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Adapter_140B2F040;
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040

struct Freer_140B47850
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Entry_140B47850
{
    unsigned int nKey;                      // 0x00
    void* pValue;                           // 0x08
    char pad10[0x18 - 0x10];
};

struct HashMap_140B47850
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B47850* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBucketCount;              // 0x20
};

// non-original: noalias, link-time code generation knew this callee doesn't keep or write through the key's address
__declspec(noalias) void sub_0000000140B46350(HashMap_140B47850* pMap, const unsigned int* pKey);   // 0x0000000140B46350

struct Registry_140B47850
{
    char pad000[0x168];
    void* tLock;                            // 0x168 (SRWLOCK)
    HashMap_140B47850 tMap;                 // 0x170
};

// Removes a key under the lock, freeing the value stored with it.
// 0x0000000140B47850
void sub_0000000140B47850(Registry_140B47850* pRegistry, unsigned int nKey)
{
    AcquireSRWLockExclusive(&pRegistry->tLock);
    HashMap_140B47850* pMap = &pRegistry->tMap;
    if (pMap->pBuckets)
    {
        unsigned int nHash = nKey;
        nHash ^= nHash >> 16;
        nHash *= 0x85EBCA6B;
        nHash ^= nHash >> 13;
        nHash *= 0xC2B2AE35;
        unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
        nSlot &= pMap->nBucketCount - 1;
        Entry_140B47850* pEntry = nullptr;
        for (unsigned int i = pMap->pBuckets[nSlot]; i != 0xFFFFFFFF; i = pMap->pNext[i])
        {
            if (pMap->pEntries[i].nKey == nKey)
            {
                pEntry = &pMap->pEntries[i];
                break;
            }
        }
        if (pEntry)
        {
            if (void* pValue = pEntry->pValue)
                ((Freer_140B47850*)sub_0000000140B2F040())->Free(pValue);
            sub_0000000140B46350(pMap, &nKey);
        }
    }
    ReleaseSRWLockExclusive(&pRegistry->tLock);
}
