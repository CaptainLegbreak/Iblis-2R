#include "D2R/Allocator.h"
// Deleter: destroys the object's three Steam callbacks (unregistering each one that is registered) and its callable,
// then frees the object.

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct CallbackBase_140748830
{
    const void* pVtbl;                      // 0x00
    unsigned char nCallbackFlags;           // 0x08
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x68];                                              // +0x00
    void (*pUnregisterCallback)(CallbackBase_140748830* pCallback);  // +0x68
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern const char g_0000000141666900[];   // 0x0000000141666900
extern const char g_0000000141666960[];   // 0x0000000141666960

inline void DestroyCallback_140748830(CallbackBase_140748830* pCallback, const char* pVtbl, sub_0000000140746EF0_Client*& pClient)
{
    pCallback->pVtbl = pVtbl;
    if (pCallback->nCallbackFlags & 1)
    {
        if (pClient)
        {
            pClient->pUnregisterCallback(pCallback);
            pClient = g_0000000141E51BB0;
        }
    }
}

struct Target_140748830 { virtual void Destroy(int bFree); };

struct Function_140748830
{
    unsigned long long word;
    char rest[0x20];

    void Reset()
    {
        auto target = (*(unsigned char*)&word & 1) ? (Target_140748830*)(word & ~1ull) : (Target_140748830*)this;
        if (target)
        {
            target->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_140748830
{
    char aUnk000[0x410];
    Function_140748830 tFunction;           // 0x410
    char aUnk438[0xE40 - 0x438];
    CallbackBase_140748830 tThird;          // 0xE40
    CallbackBase_140748830 tSecond;         // 0xE50
    CallbackBase_140748830 tFirst;          // 0xE60
};

struct Deleter_140748830
{
    void operator()(Object_140748830* pObject) const;
};

// 0x0000000140748830
void Deleter_140748830::operator()(Object_140748830* pObject) const
{
    if (pObject)
    {
        // the first callback's vtable is reset before the client pointer is read (the store may alias it)
        pObject->tFirst.pVtbl = g_0000000141666900;
        sub_0000000140746EF0_Client* pClient = g_0000000141E51BB0;
        DestroyCallback_140748830(&pObject->tFirst, g_0000000141666900, pClient);
        DestroyCallback_140748830(&pObject->tSecond, g_0000000141666960, pClient);
        DestroyCallback_140748830(&pObject->tThird, g_0000000141666960, pClient);
        pObject->tFunction.Reset();
        GetAllocator()->Free(pObject);
    }
}
