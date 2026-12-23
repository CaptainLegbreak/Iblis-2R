// Tears the object down: releases its handle and member, resets the embedded interface, then drops the shared reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern const char g_00000001417320E0[];   // 0x00000001417320E0

void sub_0000000140C028C0(void* pHandle);   // 0x0000000140C028C0
struct D2Object1404CDBA0Strc;
void sub_00000001404CDBA0(D2Object1404CDBA0Strc* pObject);   // 0x00000001404CDBA0

struct Shared_00000001404D5420
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Release();
    int nUnk0x08;
    long volatile nRefs;   // 0x0C
};

struct Object_00000001404D5420
{
    char unk0x00[0x18];
    Shared_00000001404D5420* volatile pShared;   // 0x18; volatile keeps its read after the vptr store, as the inlined member destructors order them
    void* pHandle;   // 0x20
    void** volatile pInterfaceVtbl;   // 0x28; volatile stands in for the compiler-written vptr store
    char unk0x30[0x28];
    char tMember[8];   // 0x58
};

// 0x00000001404D5420
void sub_00000001404D5420(Object_00000001404D5420* pThis)
{
    sub_0000000140C028C0(pThis->pHandle);
    sub_00000001404CDBA0((D2Object1404CDBA0Strc*)pThis->tMember);
    pThis->pInterfaceVtbl = (void**)((char*)g_00000001417320E0);
    Shared_00000001404D5420* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Release();
    }
}
