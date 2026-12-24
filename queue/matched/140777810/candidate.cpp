// Ported by tools/clone_port.py from the verified 0x0000000140EED570 (sub_0000000140EED570): the same code once relocations are masked.
// 0x0000000140EED570  destructor body: sets its own vtable, drops its reference on the shared object at +0x50
// (destroying and freeing it when this was the last), then drops to the base vtable and destroys the base at +0x18.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140EED570
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

struct Object_140EED570
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];              // 0x18
    Shared_140EED570* pShared;               // 0x50
};

extern const char g_0000000141668D40[];   // 0x0000000141668D40
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct Object_140777880 : Object_140EED570 { ~Object_140777880(); };

// 0x0000000140777810
Object_140777880::~Object_140777880()
{
    Object_140EED570* pThis = this;
    *(const void* volatile*)&pThis->pVtbl = g_0000000141668D40;
    Shared_140EED570* pShared = *(Shared_140EED570* volatile*)&pThis->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->tBase18);
}
