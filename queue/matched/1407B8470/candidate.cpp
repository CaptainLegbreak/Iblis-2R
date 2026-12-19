#include "D2R/Allocator.h"
// Deleter: destroys the owned Steam callback (unregistering it when registered) and frees the object.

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
extern const char g_0000000141753568[];   // 0x0000000141753568

struct Object_1407B8470
{
    char aUnk00[0x10];
    CallbackBase_1407B8470 tCallback;       // 0x10
};

struct Deleter_1407B8470
{
    void operator()(Object_1407B8470* pObject) const;
};

// 0x00000001407B8470
void Deleter_1407B8470::operator()(Object_1407B8470* pObject) const
{
    if (pObject)
    {
        CallbackBase_1407B8470* pCallback = &pObject->tCallback;
        pCallback->pVtbl = g_0000000141753568;
        if (pCallback->nCallbackFlags & 1)
        {
            if (g_0000000141F40E20)
                g_0000000141F40E20->pUnregisterCallback(pCallback);
        }
        GetAllocator()->Free(pObject);
    }
}
