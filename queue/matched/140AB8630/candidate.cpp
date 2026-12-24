struct SRWLOCK_140AB8630 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140AB8630* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140AB8630* pLock);
extern "C" long _InterlockedExchangeAdd(volatile long* p, long n);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Block_140AB8630
{
    unsigned int nRefs;                     // 0x00
    unsigned int nUsed;                     // 0x04
    unsigned long long nUnknown;            // 0x08
};
struct Header_140AB8630
{
    unsigned int nPrefix;                   // 0x00
    unsigned int nOffset;                   // 0x04
    unsigned long long nUnknown;            // 0x08
};
struct Adapter_140AB5FD0
{
    void* pPrefix;                          // 0x00
    void (*pfnFree)(void* pContext, void* pMemory, const char* pName, unsigned long long nSize, bool b, const char* pFile, int nLine);   // 0x08
    void* pContext;                         // 0x10
};
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
struct Guard_140AB8630
{
    SRWLOCK_140AB8630* pLock;
    Guard_140AB8630(SRWLOCK_140AB8630* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_140AB8630() { ReleaseSRWLockExclusive(pLock); }
};
struct Owner_140AB8630
{
    Block_140AB8630* pFirst;                        // 0x00
    Block_140AB8630* pCurrent;                      // 0x08
    volatile long nBlocks;                  // 0x10
    unsigned int nPad;                      // 0x14
    SRWLOCK_140AB8630 tLock;                        // 0x18

    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};
// Drops one reference on the block that an allocation lies in: the current block is reset, any other is freed.
// 0x0000000140AB8630
void Owner_140AB8630::sub_0000000140AB8630(char* pMemory)
{
    Header_140AB8630* const pHeader = (Header_140AB8630*)pMemory - 1;
    Block_140AB8630* const pBlock = (Block_140AB8630*)((char*)pHeader - pHeader->nOffset) - 1;
    bool bFree = false;
    {
        Guard_140AB8630 tGuard(&tLock);
        pBlock->nRefs--;
        if (pBlock->nRefs == 0)
    {
        if (pBlock == pCurrent)
        {
            pCurrent->nUsed = 0;
        }
        else
        {
            if (pFirst == pBlock)
                pFirst = pCurrent;
            bFree = true;
        }
    }
    }
    if (bFree)
    {
        Adapter_140AB5FD0* const pAllocator = sub_0000000140AB5FD0();
        pAllocator->pfnFree(pAllocator->pContext, pBlock, nullptr, 0, false, nullptr, 0);
        _InterlockedExchangeAdd(&nBlocks, -1);
    }
}
