extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct sub_00000001407FF5A0_Object
{
    unsigned char aUnknown00[0x48];
    volatile int bEnabled;
    unsigned char aUnknown4C[0x2C];
    long volatile nPending;
    unsigned char aUnknown7C[4];
    void* hSemaphore;
};

// 0x00000001407FF5A0
void sub_00000001407FF5A0(sub_00000001407FF5A0_Object* pObject)
{
    if (!pObject->bEnabled)
    {
        return;
    }
    long nCount = pObject->nPending;
    while (nCount > 0)
    {
        long nPrevious = _InterlockedCompareExchange(&pObject->nPending, 0, nCount);
        if (nPrevious == nCount)
        {
            if (pObject->nPending >= 0)
            {
                (void)pObject->nPending;
            }
            ReleaseSemaphore(pObject->hSemaphore, nCount, nullptr);
            return;
        }
        nCount = nPrevious;
    }
}
