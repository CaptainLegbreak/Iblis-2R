#include "D2R/Allocator.h"
// Scalar deleting destructor of a Steam callback: resets the vtable, unregisters the callback when registered, and
// frees the object through the default allocator when asked.

struct CallbackBase_140748740
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_140748740* pCallback);  // +0x68
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern const char g_0000000141666980[];   // 0x0000000141666980

// 0x0000000140748740
CallbackBase_140748740* sub_0000000140748740(CallbackBase_140748740* pCallback, unsigned int nFlags)
{
    pCallback->pVtbl = g_0000000141666980;
    if (pCallback->nCallbackFlags & 1)
    {
        if (g_0000000141E51BB0)
            g_0000000141E51BB0->pUnregisterCallback(pCallback);
    }
    if (nFlags & 1)
    {
        GetAllocator()->Free(pCallback);
    }
    return pCallback;
}
