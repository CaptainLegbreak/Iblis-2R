// Tears the object down: clears the member at +0x20, drops the shared object at +0x18 (destroying and freeing it on the last
// reference, through the installed free hook or the default free), then releases the two handles at +0x10 and +0x08.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Array_1409065C0;
void sub_00000001409065C0(Array_1409065C0* pArray);   // 0x00000001409065C0
void sub_00000001407DBB70(void* pHandle);   // 0x00000001407DBB70

struct Shared_0000000140962420
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140962420
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    Shared_0000000140962420* pShared;       // 0x18
    char aMember[8];                        // 0x20
};

// 0x0000000140962420
void sub_0000000140962420(Object_0000000140962420* pThis)
{
    sub_00000001409065C0((Array_1409065C0*)pThis->aMember);
    Shared_0000000140962420* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    if (pThis->pSecond)
        sub_00000001407DBB70(pThis->pSecond);
    if (pThis->pFirst)
        sub_00000001407DBB70(pThis->pFirst);
}
