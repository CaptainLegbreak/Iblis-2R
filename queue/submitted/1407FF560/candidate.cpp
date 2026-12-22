#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

struct sub_00000001407FF560_Object
{
    unsigned char aUnknown00[0x78];
    long volatile nPending;
    unsigned char aUnknown7C[4];
    void* hSemaphore;
};

// 0x00000001407FF560
void sub_00000001407FF560(sub_00000001407FF560_Object* pObject)
{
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
