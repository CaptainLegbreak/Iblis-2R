#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

struct sub_000000014078E480_Object
{
    unsigned char aUnknown00[0x48];
    volatile int bEnabled;
    unsigned char aUnknown4C[0x2C];
    long volatile nPending;
    unsigned char aUnknown7C[4];
    void* hSemaphore;
};

// 0x000000014078E480
void sub_000000014078E480(sub_000000014078E480_Object* pObject)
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
