struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_1408FBEF0
{
    bool bActive;                           // 0x00
    void* pHandle;                          // 0x08
};

struct Entries_1408FBEF0
{
    Entry_1408FBEF0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Registry_1408FBEF0
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Entries_1408FBEF0 tFirst;               // 0x08
    Entries_1408FBEF0 tSecond;              // 0x20
};

struct Node_1408FBEF0
{
    char aPad000[0x58];
    unsigned char nFlags;                   // 0x58
    char aPad059[0x148 - 0x59];
    void* pHandle;                          // 0x148
};

struct Manager_1408FBEF0
{
    char aPad0000[0x3448];
    Registry_1408FBEF0 tRegistry;           // 0x3448

    void Unregister(Node_1408FBEF0* pNode);
};

inline void Deactivate(Entries_1408FBEF0& tEntries, void* pHandle)
{
    Entry_1408FBEF0* pEnd = tEntries.pData + tEntries.nCount;
    for (Entry_1408FBEF0* p = tEntries.pData; p != pEnd; ++p)
    {
        if (p->pHandle == pHandle)
        {
            p->bActive = false;
            return;
        }
    }
}

// Marks the node's handle inactive in the registry list its flag picks (bit 2: the first list), under the
// registry's lock, then forgets the handle.
// 0x00000001408FBEF0
void Manager_1408FBEF0::Unregister(Node_1408FBEF0* pNode)
{
    void* pHandle = pNode->pHandle;
    if (!pHandle)
        return;
    Registry_1408FBEF0* pRegistry = &tRegistry;
    if (pNode->nFlags & 4)
    {
        AcquireSRWLockExclusive(&pRegistry->tLock);
        Deactivate(pRegistry->tFirst, pHandle);
    }
    else
    {
        AcquireSRWLockExclusive(&pRegistry->tLock);
        Deactivate(pRegistry->tSecond, pHandle);
    }
    ReleaseSRWLockExclusive(&pRegistry->tLock);
    pNode->pHandle = nullptr;
}
