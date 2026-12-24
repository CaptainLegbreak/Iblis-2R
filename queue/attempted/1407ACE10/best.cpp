struct CRITICAL_SECTION_1407ACE10
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1407ACE10* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1407ACE10* pCriticalSection);

struct Lock_1407ACE10
{
    CRITICAL_SECTION_1407ACE10* pLock;

    Lock_1407ACE10(CRITICAL_SECTION_1407ACE10* pCriticalSection) : pLock(pCriticalSection)
    {
        EnterCriticalSection(pLock);
    }
    ~Lock_1407ACE10()
    {
        LeaveCriticalSection(pLock);
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Link_1407ACE10
{
    Link_1407ACE10* pNext;                  // 0x00
    Link_1407ACE10* pPrev;                  // 0x08
};

struct Buffer_1407ACE10
{
    int n00;                                // 0x00
    int nSize;                              // 0x04
    Link_1407ACE10 tLink;                   // 0x08
};

struct FreeList_1407ABC70;
void sub_00000001407ABC70(FreeList_1407ABC70* pList, Buffer_1407ACE10* pBuffer);   // 0x00000001407ABC70

struct Pool_1407ACE10
{
    int nUsed;                              // 0x00
    int nFree;                              // 0x04
    char pad08[0x10 - 0x08];
    CRITICAL_SECTION_1407ACE10 tLock;       // 0x10
    FreeList_1407ABC70* pList;              // 0x38
    char pad40[0x60 - 0x40];

    __forceinline void Release(Buffer_1407ACE10* pBuffer)
    {
        Lock_1407ACE10 tGuard(&tLock);
        ++nFree;
        --nUsed;
        sub_00000001407ABC70(pList, pBuffer);
    }
};

struct BufferManager_1407ACE10
{
    char pad000[0x130];
    Pool_1407ACE10 tSmall;                  // 0x130
    Pool_1407ACE10 tMedium;                 // 0x190
    Pool_1407ACE10 tLarge;                  // 0x1F0
};

// Unlinks a buffer and gives it back to the pool for its size class, or to the allocator when it is too big for any.
// 0x00000001407ACE10
void sub_00000001407ACE10(BufferManager_1407ACE10* pThis, Buffer_1407ACE10* pBuffer)
{
    unsigned int nTotal = pBuffer->nSize + 0x18;
    if (pBuffer->tLink.pNext)
    {
        pBuffer->tLink.pPrev->pNext = pBuffer->tLink.pNext;
        pBuffer->tLink.pNext->pPrev = pBuffer->tLink.pPrev;
    }
    pBuffer->tLink.pPrev = nullptr;
    pBuffer->tLink.pNext = nullptr;

    if (nTotal <= 0x200)
        pThis->tSmall.Release(pBuffer);
    else if (nTotal <= 0x800)
        pThis->tMedium.Release(pBuffer);
    else if (nTotal <= 0x2000)
        pThis->tLarge.Release(pBuffer);
    else
        sub_0000000140B3AC60()->Free(pBuffer);
}
