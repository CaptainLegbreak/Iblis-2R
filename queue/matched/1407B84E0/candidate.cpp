#include "D2R/Allocator.h"
// Deleter: destroys the object's three Steam callbacks (unregistering each one that is registered) and its callable,
// then frees the object.

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct CallbackBase_1407B84E0
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_00000001407B6C00_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_1407B84E0* pCallback);  // +0x68
};

typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
extern const char g_00000001417534E8[];   // 0x00000001417534E8
extern const char g_0000000141753528[];   // 0x0000000141753528

inline void DestroyCallback_1407B84E0(CallbackBase_1407B84E0* pCallback, const char* pVtbl, sub_00000001407B6C00_Client*& pClient)
{
    pCallback->pVtbl = pVtbl;
    if (pCallback->nCallbackFlags & 1)
    {
        if (pClient)
        {
            pClient->pUnregisterCallback(pCallback);
            pClient = g_0000000141F40E20;
        }
    }
}

struct Target_1407B84E0 { virtual void Destroy(int bFree); };

struct Function_1407B84E0
{
    unsigned long long word;
    char rest[0x20];

    void Reset()
    {
        auto target = (*(unsigned char*)&word & 1) ? (Target_1407B84E0*)(word & ~1ull) : (Target_1407B84E0*)this;
        if (target)
        {
            target->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1407B84E0
{
    char aUnk000[0x410];
    Function_1407B84E0 tFunction;           // 0x410
    char aUnk438[0xE40 - 0x438];
    CallbackBase_1407B84E0 tThird;          // 0xE40
    CallbackBase_1407B84E0 tSecond;         // 0xE50
    CallbackBase_1407B84E0 tFirst;          // 0xE60
};

struct Deleter_1407B84E0
{
    void operator()(Object_1407B84E0* pObject) const;
};

// 0x00000001407B84E0
void Deleter_1407B84E0::operator()(Object_1407B84E0* pObject) const
{
    if (pObject)
    {
        // the first callback's vtable is reset before the client pointer is read (the store may alias it)
        pObject->tFirst.pVtbl = g_00000001417534E8;
        sub_00000001407B6C00_Client* pClient = g_0000000141F40E20;
        DestroyCallback_1407B84E0(&pObject->tFirst, g_00000001417534E8, pClient);
        DestroyCallback_1407B84E0(&pObject->tSecond, g_0000000141753528, pClient);
        DestroyCallback_1407B84E0(&pObject->tThird, g_0000000141753528, pClient);
        pObject->tFunction.Reset();
        GetAllocator()->Free(pObject);
    }
}
