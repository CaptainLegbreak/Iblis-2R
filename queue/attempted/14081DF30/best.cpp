struct CRITICAL_SECTION_14081DF30
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14081DF30* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14081DF30* pCriticalSection);

struct Lock_14081DF30
{
    CRITICAL_SECTION_14081DF30* pLock;

    Lock_14081DF30(CRITICAL_SECTION_14081DF30* pCriticalSection) : pLock(pCriticalSection)
    {
        EnterCriticalSection(pLock);
    }
    ~Lock_14081DF30()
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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Link_14081DF30
{
    Link_14081DF30* pNext;                  // 0x00
    Link_14081DF30* pPrev;                  // 0x08
};

struct Buffer_14081DF30
{
    int n00;                                // 0x00
    int nSize;                              // 0x04
    Link_14081DF30 tLink;                   // 0x08
};

struct FreeList_14081CD90;
void sub_000000014081CD90(FreeList_14081CD90* pList, Buffer_14081DF30* pBuffer);   // 0x000000014081CD90

struct Pool_14081DF30
{
    int nUsed;                              // 0x00
    int nFree;                              // 0x04
    char pad08[0x10 - 0x08];
    CRITICAL_SECTION_14081DF30 tLock;       // 0x10
    FreeList_14081CD90* pList;              // 0x38
    char pad40[0x60 - 0x40];

    __forceinline void Release(Buffer_14081DF30* pBuffer)
    {
        Lock_14081DF30 tGuard(&tLock);
        ++nFree;
        --nUsed;
        sub_000000014081CD90(pList, pBuffer);
    }
};

struct BufferManager_14081DF30
{
    char pad000[0x130];
    Pool_14081DF30 tSmall;                  // 0x130
    Pool_14081DF30 tMedium;                 // 0x190
    Pool_14081DF30 tLarge;                  // 0x1F0
};

// Unlinks a buffer and gives it back to the pool for its size class, or to the allocator when it is too big for any.
// 0x000000014081DF30
void sub_000000014081DF30(BufferManager_14081DF30* pThis, Buffer_14081DF30* pBuffer)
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
        sub_0000000140BB4BD0()->Free(pBuffer);
}
