// Takes an aligned block from a list of heaps: starts at the heap with the most room seen so far, looks for a gap between the
// blocks of each heap in address order, and adds a heap when none fits.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Heap_1409A4350;
struct Block_1409A4350
{
    unsigned long long nAligned;            // 0x00
    unsigned long long nAddress;            // 0x08
    Block_1409A4350* pPrev;                 // 0x10
    Block_1409A4350* pNext;                 // 0x18
    Heap_1409A4350* pHeap;                  // 0x20
    unsigned long long nSize;               // 0x28
    unsigned long long nRequested;          // 0x30
    unsigned int nMagic;                    // 0x38
};
struct Heap_1409A4350
{
    unsigned long long nBase;               // 0x00
    Heap_1409A4350* pPrev;                  // 0x08
    Heap_1409A4350* pNext;                  // 0x10
    void* p18;                              // 0x18
    unsigned long long nSize;               // 0x20
    unsigned long long nUsed;               // 0x28
    Block_1409A4350* pFirst;                // 0x30
};
struct Allocator_1409A4350
{
    void* p00;                              // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    char unk0x30[0x18];
    Heap_1409A4350* pFirstHeap;             // 0x48
    Heap_1409A4350* pRoomiest;              // 0x50
    char unk0x58[0x10];
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    char unk0x78[0x08];
    unsigned int nMaxAlign;                 // 0x80
    char unk0x84[0x0C];
    unsigned long long nUsed;               // 0x90
    char unk0x98[0x10];
    unsigned int nEmptyRequests;            // 0xA8
    unsigned int nBadAligns;                // 0xAC
};
Heap_1409A4350* sub_00000001409A42A0(Allocator_1409A4350* pThis, unsigned long long nSize);   // 0x00000001409A42A0
Block_1409A4350* sub_00000001409A4B00(Allocator_1409A4350* pThis, void** ppFirst, void** ppFree, unsigned long long nAddress);   // 0x00000001409A4B00

#define ALIGN_BLOCK(p) (p)->nAligned = (nAlign - 1 + (p)->nAddress) & ~nMask

struct Guard_1409A4350
{
    CRITICAL_SECTION* pLock;
    explicit Guard_1409A4350(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_1409A4350() { LeaveCriticalSection(pLock); }
};

// 0x00000001409A4350
Block_1409A4350* sub_00000001409A4350(Allocator_1409A4350* pThis, unsigned long long nSize, unsigned long long nAlign, void* pOwner)
{
    const unsigned long long nMask = nAlign - 1;
    if ((nAlign & nMask) || nAlign > pThis->nMaxAlign)
    {
        ++pThis->nBadAligns;
        return nullptr;
    }
    const unsigned long long nTotal = nSize - 1 + nAlign;
    Guard_1409A4350 tGuard(&pThis->tLock);
    if (!nTotal)
    {
        ++pThis->nEmptyRequests;
        return sub_00000001409A4350(pThis, 1, nAlign, pOwner);
    }
    Heap_1409A4350* pHeap = pThis->pFirstHeap;
    if (!pHeap)
    {
        pHeap = pThis->pFirstHeap = sub_00000001409A42A0(pThis, nTotal);
        if (!pHeap)
            return nullptr;
    }
    int bFromRoomiest = 0;
    unsigned long long nMostRoom = 0;
    Heap_1409A4350* pRoomiest = pThis->pRoomiest;
    if (pRoomiest)
    {
        nMostRoom = pRoomiest->nSize - pRoomiest->nUsed;
        if (nMostRoom > nTotal)
        {
            pHeap = pRoomiest;
            bFromRoomiest = 1;
        }
    }
    while (pHeap)
    {
        const unsigned long long nRoom = pHeap->nSize - pHeap->nUsed;
        if (nMostRoom < nRoom)
        {
            pThis->pRoomiest = pHeap;
            nMostRoom = nRoom;
        }
        if (nRoom < nTotal)
        {
            if (pHeap->pNext)
            {
                pHeap = pHeap->pNext;
                continue;
            }
            if (bFromRoomiest == 1)
            {
                pHeap = pThis->pFirstHeap;
                bFromRoomiest = 0;
                continue;
            }
            pHeap->pNext = sub_00000001409A42A0(pThis, nTotal);
            if (!pHeap->pNext)
                return nullptr;
            pHeap->pNext->pPrev = pHeap;
            pHeap = pHeap->pNext;
        }
        Block_1409A4350* pBlock = pHeap->pFirst;
        if (!pBlock)
        {
            pHeap->pFirst = sub_00000001409A4B00(pThis, &pThis->p68, &pThis->p70, pHeap->nBase);
            pHeap->pFirst->nMagic = 0xC001C0DE;
            pHeap->pFirst->pPrev = nullptr;
            pHeap->pFirst->pNext = nullptr;
            pHeap->pFirst->pHeap = pHeap;
            pHeap->pFirst->nSize = nTotal;
            pHeap->pFirst->nRequested = nSize;
            pHeap->nUsed += nTotal;
            pThis->nUsed += nTotal;
            pBlock = pHeap->pFirst;
            ALIGN_BLOCK(pBlock);
            return pBlock;
        }
        if (pBlock->nAddress - pHeap->nBase >= nTotal)
        {
            pHeap->pFirst->pPrev = sub_00000001409A4B00(pThis, &pThis->p68, &pThis->p70, pHeap->nBase);
            pHeap->pFirst->pPrev->pNext = pHeap->pFirst;
            pHeap->pFirst = pHeap->pFirst->pPrev;
            pHeap->pFirst->nMagic = 0xC001C0DE;
            pHeap->pFirst->pPrev = nullptr;
            pHeap->pFirst->pHeap = pHeap;
            pHeap->pFirst->nSize = nTotal;
            pHeap->pFirst->nRequested = nSize;
            pHeap->nUsed += nTotal;
            pThis->nUsed += nTotal;
            pBlock = pHeap->pFirst;
            ALIGN_BLOCK(pBlock);
            return pBlock;
        }
        while (pBlock)
        {
            Block_1409A4350* pNext = pBlock->pNext;
            if (!pNext)
            {
                if (pHeap->nSize - pBlock->nAddress - pBlock->nSize + pHeap->nBase >= nTotal)
                {
                    pBlock->pNext = sub_00000001409A4B00(pThis, &pThis->p68, &pThis->p70, pBlock->nAddress + pBlock->nSize);
                    pBlock->pNext->pPrev = pBlock;
                    pBlock = pBlock->pNext;
                    pBlock->pNext = nullptr;
                    pBlock->nMagic = 0xC001C0DE;
                    pBlock->pHeap = pHeap;
                    pBlock->nSize = nTotal;
                    pBlock->nRequested = nSize;
                    pHeap->nUsed += nTotal;
                    pThis->nUsed += nTotal;
                    ALIGN_BLOCK(pBlock);
                    return pBlock;
                }
                break;
            }
            if (pNext->nAddress - pBlock->nAddress - pBlock->nSize >= nTotal)
            {
                Block_1409A4350* pNew = sub_00000001409A4B00(pThis, &pThis->p68, &pThis->p70, pBlock->nAddress + pBlock->nSize);
                pNew->nMagic = 0xC001C0DE;
                pNew->pNext = pBlock->pNext;
                pNew->nRequested = nSize;
                pNew->pPrev = pBlock;
                pNew->nSize = nTotal;
                pNew->pHeap = pHeap;
                pBlock->pNext->pPrev = pNew;
                pBlock->pNext = pNew;
                pHeap->nUsed += nTotal;
                pThis->nUsed += nTotal;
                ALIGN_BLOCK(pNew);
                return pNew;
            }
            pBlock = pNext;
        }
        Heap_1409A4350* pNextHeap = pHeap->pNext;
        if (!pNextHeap)
        {
            if (bFromRoomiest - 1 == 0)
            {
                pHeap = pThis->pFirstHeap;
                bFromRoomiest = 0;
                continue;
            }
            pHeap->pNext = sub_00000001409A42A0(pThis, nTotal);
            if (!pHeap->pNext)
                return nullptr;
            pHeap->pNext->pPrev = pHeap;
            pNextHeap = pHeap->pNext;
        }
        pHeap = pNextHeap;
    }
    return nullptr;
}
