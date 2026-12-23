extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_00000001417B0018[];   // 0x00000001417B0018
extern void* g_00000001417B0038[];   // 0x00000001417B0038
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Member30_140EDE7B0
{
    char aData[8];
    ~Member30_140EDE7B0();   // 0x0000000140F0A650
};

struct RefCounted_140F47840
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                    // 0x08
};

struct Object_140F47840
{
    void** volatile pVtbl;
    char pad0x08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad0x20[0x10];
    Member30_140EDE7B0 tMember;             // 0x30
    char pad0x38[0x68 - 0x38];
    RefCounted_140F47840* pRef;                    // 0x68
};

// Destructor: drops the reference at 0x68, then runs the base destructor (member at 0x30, both vtables reset).
// 0x0000000140F47840
void sub_0000000140F47840(Object_140F47840* pThis)
{
    pThis->pVtbl = g_00000001417B0018;
    pThis->pSecondVtbl = g_00000001417B0038;
    RefCounted_140F47840* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    pThis->tMember.~Member30_140EDE7B0();
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_00000001417320E0);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
}
