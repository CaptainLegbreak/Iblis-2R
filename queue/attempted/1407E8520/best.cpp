typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Buffers_1407E6BB0
{
    void* pFirst;   // 0x00
    void* pSecond;   // 0x08
};
void sub_00000001407E7000(Buffers_1407E6BB0* pBuffers);   // 0x00000001407E7000
void sub_00000001407E6BB0(Buffers_1407E6BB0* pBuffers);   // 0x00000001407E6BB0

inline void FreeBlock_1407E8520(void*& pBlock)
{
    if (pBlock)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBlock, 0);
        else
            sub_00000001407E3030(pBlock, 0);
        pBlock = nullptr;
    }
}

struct Object_1407E8520
{
    void* pUnknown;                         // 0x00
    void* pBlock;                           // 0x08
    unsigned long long nSize;               // 0x10
    Buffers_1407E6BB0 tBuffers;             // 0x18
    char pad28[0x08];
    volatile long nState;                   // 0x30
};

// Frees the block, resets the buffers and the state, and frees the block again (it may have been refilled).
// 0x00000001407E8520
Object_1407E8520* sub_00000001407E8520(Object_1407E8520* pObject)
{
    FreeBlock_1407E8520(pObject->pBlock);
    pObject->nSize = 0;
    sub_00000001407E7000(&pObject->tBuffers);
    _InterlockedExchange(&pObject->nState, (long)pObject->nSize);
    sub_00000001407E6BB0(&pObject->tBuffers);
    FreeBlock_1407E8520(pObject->pBlock);
    return pObject;
}
