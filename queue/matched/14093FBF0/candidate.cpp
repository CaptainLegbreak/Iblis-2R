
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_14093FBF0
{
    virtual ~Counted_14093FBF0();
    long volatile nRefs;            // 0x08
};

struct Handle_0000000140F23F80
{
    Counted_14093FBF0* pObject;     // 0x00
};

void sub_0000000140940110(Handle_0000000140F23F80* pThis);   // 0x0000000140940110

// 0x000000014093FBF0
void sub_000000014093FBF0(Handle_0000000140F23F80* pHandle)
{
    sub_0000000140940110(pHandle);
    Counted_14093FBF0* pObject = pHandle->pObject;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_14093FBF0();
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pObject, 0);
        }
        else
        {
            sub_0000000140771F10(pObject, 0);
        }
    }
}
