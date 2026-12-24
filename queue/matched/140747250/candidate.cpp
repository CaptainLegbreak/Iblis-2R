#include "D2R/Allocator.h"
// Accessor shape read from the disassembly.

// Scalar deleting destructor of a Steam callback: resets the vtable, unregisters the callback when registered, and
// frees the object through the default allocator when asked.

struct CallbackBase_140747250
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_140747250* pCallback);  // +0x68
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern const char g_0000000141666900[];   // 0x0000000141666900

// 0x0000000140747250
CallbackBase_140747250* sub_0000000140747250(CallbackBase_140747250* pCallback, unsigned int nFlags)
{
    pCallback->pVtbl = g_0000000141666900;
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
