struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Reset();
    char pad08[0x40];
    int nState;
};

struct Span
{
    Entry* pData;
    unsigned long long nSize;
    Entry* begin() { return pData; }
    Entry* end() { return pData + nSize; }
};

struct Pool
{
    void* pVtable;
    Span tEntries;
    char pad18[0x148];
    void* pHead;
    void* pTail;
    _RTL_SRWLOCK tLock;
    bool bDirty;
};

// 0x0000000140C88F60
void sub_0000000140C88F60(Pool* pPool)
{
    AcquireSRWLockExclusive(&pPool->tLock);
    pPool->pHead = nullptr;
    pPool->pTail = nullptr;
    pPool->bDirty = false;
    for (Entry& tEntry : pPool->tEntries)
    {
        tEntry.nState = 0;
        tEntry.Reset();
    }
    ReleaseSRWLockExclusive(&pPool->tLock);
}
