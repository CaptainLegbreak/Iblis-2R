#include <intrin.h>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Handle_0000000140F23F80;
void sub_0000000140F17CF0(Handle_0000000140F23F80* pThis);   // 0x0000000140F17CF0
struct Handle_14093FBF0;
void sub_0000000140940110(Handle_0000000140F23F80* pThis);   // 0x0000000140940110
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140F16970(void*);   // 0x0000000140F16970
void sub_0000000140F165E0(void*);   // 0x0000000140F165E0

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(void*);             // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70

struct First_140F17590
{
    char aUnknown00[0x40];
    char tListeners[8];                     // 0x40
};
struct Second_140F17590
{
    char aUnknown00[0x70];
    char tListeners[8];                     // 0x70
};
struct Object_140F17590
{
    char aUnknown000[0x14];
    unsigned short nFlags;                  // 0x014
    char aUnknown016[0x12C - 0x16];
    bool bReady;                            // 0x12C
    char aUnknown12D[0x190 - 0x12D];
    First_140F17590* pFirst;                // 0x190
    void* p198;                             // 0x198
    Second_140F17590* pSecond;              // 0x1A0
    void* p1A8;                             // 0x1A8
    char aUnknown1B0[0x1D0 - 0x1B0];
    Shared_00000001405A5060* pShared;       // 0x1D0

    void ReleaseShared()
    {
        Shared_00000001405A5060* pLast = pShared;
        if (pLast)
        {
            pShared = nullptr;
            if (_InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            {
                pLast->Destroy(0);
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pLast, 0);
                else
                    sub_0000000140771F10(pLast, 0);
            }
        }
    }
    void Detach();
};

// Lets go of the shared object, stops listening to both sources and drops them, and marks the object as not set up.
// 0x0000000140F17590
void Object_140F17590::Detach()
{
    ReleaseShared();
    if (First_140F17590* pSource = pFirst)
    {
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F16970;
        tDelegate.pObject = sub_00000001402DCFB0(this);
        sub_00000001408D2A70(pSource->tListeners, &tDelegate);
    }
    sub_0000000140F17CF0((Handle_0000000140F23F80*)&pFirst);
    if (Second_140F17590* pSource = pSecond)
    {
        Delegate_140F319A0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F165E0;
        tDelegate.pObject = sub_00000001402DCFB0(this);
        sub_00000001408D2A70(pSource->tListeners, &tDelegate);
    }
    sub_0000000140940110((Handle_0000000140F23F80*)((Handle_14093FBF0*)&pSecond));
    nFlags &= ~0x10;
    bReady = false;
}
