extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Block_140724D60
{
    Block_140724D60* pNext;
};

struct FreeList_140724D60
{
    Block_140724D60* pHead;
    char unk08[0x18];
};

struct Pool_140724D60
{
    char unk00[0xC0];
    FreeList_140724D60 aLists[3];           // 0xC0, 0xE0, 0x100: size classes 1 to 3
};

struct Handle_140724D60
{
    char unk00[0x30];
    Block_140724D60* pBlock;                // 0x30
    int nClass;                             // 0x38
};

struct Owner_140724D60
{
    // Returns the handle's block to the pool's free list for its size class (under the lock, if one is given) and clears the handle.
    void Release(Pool_140724D60* pPool, Handle_140724D60* pHandle, void* pLock);
};

// 0x0000000140724D60
void Owner_140724D60::Release(Pool_140724D60* pPool, Handle_140724D60* pHandle, void* pLock)
{
    if (pHandle->pBlock)
    {
        if (pLock)
            AcquireSRWLockExclusive(pLock);
        Block_140724D60* pBlock = pHandle->pBlock;
        switch (pHandle->nClass)
        {
        case 1:
            pBlock->pNext = pPool->aLists[0].pHead;
            pPool->aLists[0].pHead = pBlock;
            break;
        case 2:
            pBlock->pNext = pPool->aLists[1].pHead;
            pPool->aLists[1].pHead = pBlock;
            break;
        case 3:
            pBlock->pNext = pPool->aLists[2].pHead;
            pPool->aLists[2].pHead = pBlock;
            break;
        }
        if (pLock)
            ReleaseSRWLockExclusive(pLock);
        pHandle->pBlock = nullptr;
    }
    pHandle->nClass = 0;
}
