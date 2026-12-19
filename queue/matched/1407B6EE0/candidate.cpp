#include "D2R/Allocator.h"
struct CallbackBase_1407B8470
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_00000001407B6C00_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_1407B8470* pCallback);  // +0x68
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
extern const char g_0000000141753528[];   // 0x0000000141753528

// Deleting destructor of a Steam callback: resets the vtable to the base, unregisters the callback when it is
// registered, and frees the object when asked.
// 0x00000001407B6EE0
CallbackBase_1407B8470* sub_00000001407B6EE0(CallbackBase_1407B8470* pCallback, unsigned int nFlags)
{
    pCallback->pVtbl = g_0000000141753528;
    if (pCallback->nCallbackFlags & 1)
    {
        if (g_0000000141F40E20)
            g_0000000141F40E20->pUnregisterCallback(pCallback);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pCallback);
    return pCallback;
}
