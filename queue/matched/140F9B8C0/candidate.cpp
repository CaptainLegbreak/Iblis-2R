#include <intrin.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Handle_0000000140FA82B0;
void sub_0000000140F9C020(Handle_0000000140FA82B0* pThis);   // 0x0000000140F9C020
struct Handle_1409B2840;
void sub_00000001409B2D60(Handle_0000000140FA82B0* pThis);   // 0x00000001409B2D60
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140F9ACA0(void*);   // 0x0000000140F9ACA0
void sub_0000000140F9A910(void*);   // 0x0000000140F9A910

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(void*);             // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0

struct First_140F9B8C0
{
    char aUnknown00[0x40];
    char tListeners[8];                     // 0x40
};
struct Second_140F9B8C0
{
    char aUnknown00[0x70];
    char tListeners[8];                     // 0x70
};
struct Object_140F9B8C0
{
    char aUnknown000[0x14];
    unsigned short nFlags;                  // 0x014
    char aUnknown016[0x12C - 0x16];
    bool bReady;                            // 0x12C
    char aUnknown12D[0x190 - 0x12D];
    First_140F9B8C0* pFirst;                // 0x190
    void* p198;                             // 0x198
    Second_140F9B8C0* pSecond;              // 0x1A0
    void* p1A8;                             // 0x1A8
    char aUnknown1B0[0x1D0 - 0x1B0];
    Shared_0000000140614050* pShared;       // 0x1D0

    void ReleaseShared()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast)
        {
            pShared = nullptr;
            if (_InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            {
                pLast->Destroy(0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pLast, 0);
                else
                    sub_00000001407E3030(pLast, 0);
            }
        }
    }
    void Detach();
};

// Lets go of the shared object, stops listening to both sources and drops them, and marks the object as not set up.
// 0x0000000140F9B8C0
void Object_140F9B8C0::Detach()
{
    ReleaseShared();
    if (First_140F9B8C0* pSource = pFirst)
    {
        Delegate_140FB5CD0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F9ACA0;
        tDelegate.pObject = sub_00000001403264A0(this);
        sub_00000001409443A0(pSource->tListeners, &tDelegate);
    }
    sub_0000000140F9C020((Handle_0000000140FA82B0*)&pFirst);
    if (Second_140F9B8C0* pSource = pSecond)
    {
        Delegate_140FB5CD0 tDelegate;
        tDelegate.pfnCallback = sub_0000000140F9A910;
        tDelegate.pObject = sub_00000001403264A0(this);
        sub_00000001409443A0(pSource->tListeners, &tDelegate);
    }
    sub_00000001409B2D60((Handle_0000000140FA82B0*)((Handle_1409B2840*)&pSecond));
    nFlags &= ~0x10;
    bReady = false;
}
