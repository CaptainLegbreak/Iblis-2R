#include "D2R/Allocator.h"
struct CallbackBase_1407487C0
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_1407487C0* pCallback);  // +0x68
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern const char g_0000000141666960[];   // 0x0000000141666960

// Deleting destructor of a Steam callback: resets the vtable to the base, unregisters the callback when it is
// registered, and frees the object when asked.
// 0x00000001407471D0
CallbackBase_1407487C0* sub_00000001407471D0(CallbackBase_1407487C0* pCallback, unsigned int nFlags)
{
    pCallback->pVtbl = g_0000000141666960;
    if (pCallback->nCallbackFlags & 1)
    {
        if (g_0000000141E51BB0)
            g_0000000141E51BB0->pUnregisterCallback(pCallback);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pCallback);
    return pCallback;
}
