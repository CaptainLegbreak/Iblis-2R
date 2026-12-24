#include "D2R/Allocator.h"
// Deleter: destroys the owned Steam callback (unregistering it when registered) and frees the object.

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
extern const char g_0000000141666980[];   // 0x0000000141666980

struct Object_1407487C0
{
    char aUnk00[0x10];
    CallbackBase_1407487C0 tCallback;       // 0x10
};

struct Deleter_1407487C0
{
    void operator()(Object_1407487C0* pObject) const;
};

// 0x00000001407487C0
void Deleter_1407487C0::operator()(Object_1407487C0* pObject) const
{
    if (pObject)
    {
        CallbackBase_1407487C0* pCallback = &pObject->tCallback;
        pCallback->pVtbl = g_0000000141666980;
        if (pCallback->nCallbackFlags & 1)
        {
            if (g_0000000141E51BB0)
                g_0000000141E51BB0->pUnregisterCallback(pCallback);
        }
        GetAllocator()->Free(pObject);
    }
}
