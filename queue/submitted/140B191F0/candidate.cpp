extern "C" long long _InterlockedExchangeAdd64(long long volatile* pAddend, long long nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)

// The engine allocator, with the slots this function uses.
struct IAllocator_140B191F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void* Reallocate(void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Slot4();
    virtual long long SizeOf(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Memory statistics: bytes in use and the number of blocks.
struct Stats_140B191F0
{
    volatile long long nBytes;              // 0x00
    volatile long long nBlocks;             // 0x08
};

// Reallocates through the engine allocator and keeps the statistics up to date: a new block, a freed block or a
// resized one.
// 0x0000000140B191F0
void* sub_0000000140B191F0(Stats_140B191F0* pStats, void* pMemory, unsigned long long nSize, unsigned long long nAlignment)
{
    IAllocator_140B191F0* pAllocator = (IAllocator_140B191F0*)sub_0000000140BB4BD0();
    long long nOldSize = 0;
    if (pMemory)
        nOldSize = pAllocator->SizeOf(pMemory);
    void* pNew = pAllocator->Reallocate(pMemory, nSize, nAlignment);
    if (pStats)
    {
        if (!pMemory)
        {
            if (pNew)
            {
                _InterlockedExchangeAdd64(&pStats->nBlocks, 1);
                _InterlockedExchangeAdd64(&pStats->nBytes, pAllocator->SizeOf(pNew));
            }
        }
        else if (!nSize)
        {
            _InterlockedExchangeAdd64(&pStats->nBlocks, -1);
            _InterlockedExchangeAdd64(&pStats->nBytes, -nOldSize);
        }
        else if (pNew)
        {
            _InterlockedExchangeAdd64(&pStats->nBytes, -nOldSize);
            _InterlockedExchangeAdd64(&pStats->nBytes, pAllocator->SizeOf(pNew));
        }
    }
    return pNew;
}
