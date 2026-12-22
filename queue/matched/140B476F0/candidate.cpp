extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct LockGuard_140B476F0
{
    _RTL_SRWLOCK* pLock;
    LockGuard_140B476F0(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B476F0() { ReleaseSRWLockExclusive(pLock); }
};

struct Registry_140B36D20
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};
Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// The registry's own allocator interface (its vtable is the registry's first word).
struct Allocator_140B3DC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B476F0
{
    unsigned int nKey;          // 0x00
    int* pData;                 // 0x08
    unsigned int nCount;        // 0x10
    unsigned int nCapacity;     // 0x14
};

struct HashMap_140B476F0
{
    unsigned int* pBuckets;     // 0x00
    Entry_140B476F0* pEntries;  // 0x08
    unsigned int* pNext;        // 0x10
    void* pAllocator;           // 0x18
    unsigned int nBucketCount;  // 0x20
};

struct Owner_140B476F0
{
    char pad000[0x168];
    _RTL_SRWLOCK tLock;         // 0x168
    HashMap_140B476F0 tMap;     // 0x170
};

inline Entry_140B476F0* Find_140B476F0(HashMap_140B476F0* pMap, unsigned int nKey)
{ return [&]() -> Entry_140B476F0* {
    unsigned int nHash = nKey;
    nHash ^= nHash >> 16;
    nHash *= 0x85EBCA6B;
    nHash ^= nHash >> 13;
    nHash *= 0xC2B2AE35;
    unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
    if (!pMap->pBuckets)
    {
        return 0;
    }
    struct W_nIndex_2 { unsigned int v; }; W_nIndex_2 w_nIndex; w_nIndex.v = pMap->pBuckets[nSlot & (pMap->nBucketCount - 1)]; unsigned int& nIndex = w_nIndex.v;
    while (nIndex != 0xFFFFFFFF)
    {
        if (pMap->pEntries[nIndex].nKey == nKey)
        {
            return &pMap->pEntries[nIndex];
        }
        nIndex = pMap->pNext[nIndex];
    }
    return 0;
}(); }

// Appends the value to the key's list under the owner's lock, doubling the list's storage when it is full.
// 0x0000000140B476F0
void sub_0000000140B476F0(Owner_140B476F0* pThis, unsigned int nKey, const int* pValue)
{
    LockGuard_140B476F0 tGuard(&pThis->tLock);
    Entry_140B476F0* pEntry = Find_140B476F0(&pThis->tMap, nKey);
    if (pEntry)
    {
        if (pEntry->nCount == pEntry->nCapacity)
        {
            unsigned int nCapacity = pEntry->nCapacity * 2;
            Registry_140B36D20* pRegistry = sub_0000000140B2F040();
            int* pData = (int*)pRegistry->pfnAlloc(pRegistry->pContext, 0, nCapacity * sizeof(int), 4, false, g_00000001415F6C40, 0);
            memcpy(pData, pEntry->pData, pEntry->nCapacity * 4);
            void* pOld = pEntry->pData;
            ((Allocator_140B3DC00*)sub_0000000140B2F040())->Free(pOld);
            pEntry->pData = pData;
            pEntry->nCapacity = nCapacity;
        }
        pEntry->pData[pEntry->nCount] = *pValue;
        ++pEntry->nCount;
    }
}
