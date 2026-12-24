struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Array_1400E8220
{
    char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390

struct Block_1400A2750
{
    unsigned long long aData[0x190 / 8];
};

extern int* g_0000000141DE1188;   // 0x0000000141DE1188

struct Channel_1400A2750
{
    void* pLock;                            // 0x00 (SRW lock)
    Array_1400E8220 tBuffer;                // 0x08
    char pad0x20[0x58 - 0x20];
    int nState;                             // 0x58
};


// The block does not alias the channel's buffer (the copy loads ahead of its stores).
// Under the lock: with a length, grows the buffer to hold it and writes the length there; without one, clears the
// block's current entry and copies the whole 0x190-byte block in. Either way marks the state 4.
// 0x00000001400A2750
void sub_00000001400A2750(Channel_1400A2750* pThis, Block_1400A2750* __restrict pBlock, unsigned int nLength)
{
    if (nLength)
    {
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)pThis);
        unsigned long long nNeeded = nLength + 4ull;
        unsigned long long nCount = pThis->tBuffer.nCount;
        sub_0000000140121390(&pThis->tBuffer, nNeeded > nCount ? nNeeded : nCount);
        *(unsigned int*)(pThis->tBuffer.pData + nLength) = nLength;
    }
    else
    {
        ((int*)pBlock)[*g_0000000141DE1188] = 0;
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)pThis);
        unsigned long long nCount = pThis->tBuffer.nCount;
        sub_0000000140121390(&pThis->tBuffer, nCount < sizeof(Block_1400A2750) ? sizeof(Block_1400A2750) : nCount);
        *(Block_1400A2750*)pThis->tBuffer.pData = *pBlock;
    }
    pThis->nState = 4;
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pThis);
}
