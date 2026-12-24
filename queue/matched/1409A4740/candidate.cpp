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

struct Chunk_1409A4740;

struct Block_1409A4740
{
    char pad00[0x10];
    Block_1409A4740* pNext;                 // 0x10
    Block_1409A4740* pPrev;                 // 0x18
    Chunk_1409A4740* pChunk;                // 0x20
    long long nSize;                        // 0x28
    char pad30[0x38 - 0x30];
    unsigned int nMagic;                    // 0x38
    char pad3C[0x40 - 0x3C];
};

struct Chunk_1409A4740
{
    char pad00[0x20];
    long long nCapacity;                    // 0x20
    long long nUsed;                        // 0x28
    Block_1409A4740* pBlocks;               // 0x30
};

struct Pool_1409A4740
{
    char pad00[0x08];
    CRITICAL_SECTION tLock;                 // 0x08
    bool bKeepChunks;                       // 0x30
    char pad31[0x38 - 0x31];
    bool bKeepEmpty;                        // 0x38
    char pad39[0x50 - 0x39];
    Chunk_1409A4740* pBestChunk;            // 0x50
    char pad58[0x68 - 0x58];
    Block_1409A4740* pFreeHead;             // 0x68
    Block_1409A4740* pFreeTail;             // 0x70
    char pad78[0x90 - 0x78];
    long long nBytesUsed;                   // 0x90
    char pad98[0xA0 - 0x98];
    long long nOverhead;                    // 0xA0
    char padA8[0xAC - 0xA8];
    int nBadFrees;                          // 0xAC
};

void FreeBlock(Pool_1409A4740* pPool, Chunk_1409A4740* pChunk);   // 0x00000001409A4860
// iblis: differs the pool and chunk types are known here

#define BLOCK_LIVE 0xC001C0DEu
#define BLOCK_DEAD 0xDEADDEADu

struct Guard_1409A4740
{
    CRITICAL_SECTION& tLock;
    Guard_1409A4740(CRITICAL_SECTION& t) : tLock(t) { EnterCriticalSection(&tLock); }
    ~Guard_1409A4740() { LeaveCriticalSection(&tLock); }
};

// Frees a block back to its pool: unlinks it from its chunk, parks it on the pool's free list, then releases
// the chunk once it is empty or remembers it as the emptiest chunk.
// 0x00000001409A4740
void sub_00000001409A4740(char* pIndex, void* pKey)
{
    Pool_1409A4740* pPool = (Pool_1409A4740*)pIndex;
    Block_1409A4740* pBlock = (Block_1409A4740*)pKey;
    if (!pBlock)
        return;

    {
        Guard_1409A4740 tGuard(pPool->tLock);
        if (pBlock->nMagic != BLOCK_LIVE)
        {
            ++pPool->nBadFrees;
        }
        else
        {
            Chunk_1409A4740* pChunk = pBlock->pChunk;
            pPool->nBytesUsed -= pBlock->nSize;
            pChunk->nUsed -= pBlock->nSize;
            pBlock->nMagic = BLOCK_DEAD;

            if (pBlock->pPrev)
                pBlock->pPrev->pNext = pBlock->pNext;
            if (pBlock->pNext)
                pBlock->pNext->pPrev = pBlock->pPrev;
            if (!pBlock->pNext)
                pChunk->pBlocks = pBlock->pPrev;
            pBlock->pPrev = nullptr;

            Block_1409A4740*& pHead = pPool->pFreeHead; Block_1409A4740*& pTail = pPool->pFreeTail;
            if (pTail) pTail->pPrev = pBlock;
            pTail = pBlock;
            if (!pHead) pHead = pBlock;
            pPool->nOverhead -= sizeof(Block_1409A4740);

            if (!pChunk->pBlocks && !pPool->bKeepEmpty)
            {
                FreeBlock(pPool, pChunk);
            }
            else if (Chunk_1409A4740* pBest = pPool->pBestChunk)
            {
                long long nBestFree = pBest->nCapacity - pBest->nUsed;
                long long nFree = pChunk->nCapacity - pChunk->nUsed;
                if (nFree > nBestFree || (nFree == nBestFree && pChunk < pBest))
                    pPool->pBestChunk = pChunk;
            }
        }
    }
}
