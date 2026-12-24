// Drops one reference on a shared block held in a global and frees it through the allocator when it was the last.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedBlock
{
    long nRefCount;
};
extern SharedBlock* g_0000000141D27710;   // 0x0000000141D27710

// 0x0000000141526760
void sub_0000000141526760()
{
    SharedBlock* pBlock = g_0000000141D27710;
    if (_InterlockedExchangeAdd(&pBlock->nRefCount, -1) - 1 <= 0)
        sub_0000000140B3AC60()->Free(pBlock);
}
