struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_14088AB00
{
    bool bActive;                           // 0x00
    void* pHandle;                          // 0x08
};

struct Entries_14088AB00
{
    Entry_14088AB00* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Registry_14088AB00
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Entries_14088AB00 tFirst;               // 0x08
    Entries_14088AB00 tSecond;              // 0x20
};

struct Node_14088AB00
{
    char aPad000[0x58];
    unsigned char nFlags;                   // 0x58
    char aPad059[0x148 - 0x59];
    void* pHandle;                          // 0x148
};

struct Manager_14088AB00
{
    char aPad0000[0x3448];
    Registry_14088AB00 tRegistry;           // 0x3448

    void Unregister(Node_14088AB00* pNode);
};

inline void Deactivate(Entries_14088AB00& tEntries, void* pHandle)
{
    Entry_14088AB00* pEnd = tEntries.pData + tEntries.nCount;
    for (Entry_14088AB00* p = tEntries.pData; p != pEnd; ++p)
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
// 0x000000014088AB00
void Manager_14088AB00::Unregister(Node_14088AB00* pNode)
{
    void* pHandle = pNode->pHandle;
    if (!pHandle)
        return;
    Registry_14088AB00* pRegistry = &tRegistry;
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
