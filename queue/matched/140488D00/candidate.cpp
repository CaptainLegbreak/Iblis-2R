// Tears the object down: releases its handle and member, resets the embedded interface, then drops the shared reference.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern const char g_0000000141645A60[];   // 0x0000000141645A60

void sub_0000000140B87CD0(void* pHandle);   // 0x0000000140B87CD0
struct D2Object1404817F0Strc;
void sub_00000001404817F0(D2Object1404817F0Strc* pObject);   // 0x00000001404817F0

struct Shared_0000000140488D00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Release();
    int nUnk0x08;
    long volatile nRefs;   // 0x0C
};

struct Object_0000000140488D00
{
    char unk0x00[0x18];
    Shared_0000000140488D00* volatile pShared;   // 0x18; volatile keeps its read after the vptr store, as the inlined member destructors order them
    void* pHandle;   // 0x20
    void** volatile pInterfaceVtbl;   // 0x28; volatile stands in for the compiler-written vptr store
    char unk0x30[0x28];
    char tMember[8];   // 0x58
};

// 0x0000000140488D00
void sub_0000000140488D00(Object_0000000140488D00* pThis)
{
    sub_0000000140B87CD0(pThis->pHandle);
    sub_00000001404817F0((D2Object1404817F0Strc*)pThis->tMember);
    pThis->pInterfaceVtbl = (void**)((char*)g_0000000141645A60);
    Shared_0000000140488D00* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Release();
    }
}
