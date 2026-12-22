struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_140B2F040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs this unit's own view of the types; same registers and sizes

struct Entry_140B47850
{
    unsigned int nKey;                      // 0x00
    void* pValue;                           // 0x08
    unsigned long long unk0x10;             // 0x10
};

struct HashMap_140B464B0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B47850* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    unsigned long long unk0x18;             // 0x18
    unsigned int nBuckets;                  // 0x20

    // Looks the key up (murmur3 finalizer hash, chained through index lists).
    Entry_140B47850* Find(const unsigned int& nKey) const
    {
        const unsigned int k = nKey;
        unsigned int nHash = k;
        nHash ^= nHash >> 16;
        nHash *= 0x85EBCA6B;
        nHash ^= nHash >> 13;
        nHash *= 0xC2B2AE35;
        const unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
        if (!pBuckets)
            return nullptr;
        unsigned int nIndex = pBuckets[nSlot & (nBuckets - 1)];
        while (nIndex != 0xFFFFFFFF && pEntries[nIndex].nKey != k)
            nIndex = pNext[nIndex];
        if (nIndex == 0xFFFFFFFF)
            return nullptr;
        return &pEntries[nIndex];
    }
};
__declspec(noalias) void sub_0000000140B46350(HashMap_140B464B0* pMap, const unsigned int* pKey);   // 0x0000000140B46350

struct Owner_140B47850
{
    char unk0x000[0x168];
    void* pLock;                            // 0x168
    HashMap_140B464B0 tBuffers;             // 0x170
};

struct LockGuard_140B47850
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_140B47850(void** pp) : pLock(reinterpret_cast<_RTL_SRWLOCK*>(pp)) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B47850() { ReleaseSRWLockExclusive(pLock); }
};

// Frees the buffer kept under the key and removes its entry, under the owner's lock.
// 0x0000000140B47850
void sub_0000000140B47850(Owner_140B47850* pThis, unsigned int nKey)
{
    const unsigned int nId = nKey;
    LockGuard_140B47850 tGuard(&pThis->pLock);
    Entry_140B47850* pEntry = pThis->tBuffers.Find(nId);
    if (pEntry)
    {
        if (void* pValue = pEntry->pValue)
            sub_0000000140B2F040()->Free(pValue);
        sub_0000000140B46350(&pThis->tBuffers, &nKey);
    }
}
