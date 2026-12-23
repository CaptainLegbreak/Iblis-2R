// Tears the object down: clears the member at +0x20, drops the shared object at +0x18 (destroying and freeing it on the last
// reference, through the installed free hook or the default free), then releases the two handles at +0x10 and +0x08.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Array_140978F90;
void sub_0000000140978F90(Array_140978F90* pArray);   // 0x0000000140978F90
void sub_000000014084CCB0(void* pHandle);   // 0x000000014084CCB0

struct Shared_00000001409D5030
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_00000001409D5030
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    Shared_00000001409D5030* pShared;       // 0x18
    char aMember[8];                        // 0x20
};

// 0x00000001409D5030
void sub_00000001409D5030(Object_00000001409D5030* pThis)
{
    sub_0000000140978F90((Array_140978F90*)pThis->aMember);
    Shared_00000001409D5030* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    if (pThis->pSecond)
        sub_000000014084CCB0(pThis->pSecond);
    if (pThis->pFirst)
        sub_000000014084CCB0(pThis->pFirst);
}
