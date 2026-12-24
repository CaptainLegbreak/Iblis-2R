typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Buffers_140775A90
{
    void* pFirst;   // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000140775EE0(Buffers_140775A90* pBuffers);   // 0x0000000140775EE0
void sub_0000000140775A90(Buffers_140775A90* pBuffers);   // 0x0000000140775A90

inline void FreeBlock_140777400(void*& pBlock)
{
    if (pBlock)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBlock, 0);
        else
            sub_0000000140771F10(pBlock, 0);
        pBlock = nullptr;
    }
}

struct Object_140777400
{
    void* pUnknown;                         // 0x00
    void* pBlock;                           // 0x08
    unsigned long long nSize;               // 0x10
    Buffers_140775A90 tBuffers;             // 0x18
    char pad28[0x08];
    volatile long nState;                   // 0x30
};

// Frees the block, resets the buffers and the state, and frees the block again (it may have been refilled).
// 0x0000000140777400
Object_140777400* sub_0000000140777400(Object_140777400* pObject)
{
    FreeBlock_140777400(pObject->pBlock);
    pObject->nSize = 0;
    sub_0000000140775EE0(&pObject->tBuffers);
    _InterlockedExchange(&pObject->nState, (long)pObject->nSize);
    sub_0000000140775A90(&pObject->tBuffers);
    FreeBlock_140777400(pObject->pBlock);
    return pObject;
}
