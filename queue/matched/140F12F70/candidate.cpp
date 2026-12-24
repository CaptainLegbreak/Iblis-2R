// 0x0000000140F12F70  lane 2r-djd1
// Destructor body: drops the reference held at +0x58 (destroying and freeing the object on the last one), resets
// the vtable to the base's and destroys the member at +0x18.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F12F70
{
    virtual void Destruct(int nFlags);
    long volatile nRefs;                    // 0x08
};

extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct Object_140F12F70
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    char aMember18[0x40];                   // 0x18
    Shared_140F12F70* pShared;              // 0x58
};

// 0x0000000140F12F70
void sub_0000000140F12F70(Object_140F12F70* pObject)
{
    Shared_140F12F70* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destruct(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    pObject->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pObject->aMember18);
}
