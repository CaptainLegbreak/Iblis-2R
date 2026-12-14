// Drops the object's shared reference at 0x48 and frees its buffer at 0x10, clearing the buffer pointer.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_14093CBB0
{
    char unk0x00[0x10];
    void* pBuffer;                          // 0x10
    char unk0x18[0x30];
    Shared_0000000140614050* pShared;       // 0x48
};

// 0x000000014093CBB0
void sub_000000014093CBB0(Object_14093CBB0* pObject)
{
    Shared_0000000140614050* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    if (pObject->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject->pBuffer, 0);
        else
            sub_00000001407E3030(pObject->pBuffer, 0);
        pObject->pBuffer = 0;
    }
}
