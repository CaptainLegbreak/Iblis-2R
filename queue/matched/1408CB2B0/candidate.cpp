// Drops the object's shared reference at 0x40 and frees its buffer at 0x10, clearing the buffer pointer.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_1408CB2B0
{
    char unk0x00[0x10];
    void* pBuffer;                          // 0x10
    char unk0x18[0x28];
    Shared_00000001405A5060* pShared;       // 0x40
};

// 0x00000001408CB2B0
void sub_00000001408CB2B0(Object_1408CB2B0* pObject)
{
    Shared_00000001405A5060* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    if (pObject->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject->pBuffer, 0);
        else
            sub_0000000140771F10(pObject->pBuffer, 0);
        pObject->pBuffer = 0;
    }
}
