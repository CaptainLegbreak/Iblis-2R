// Destructor: releases the shared owner at +0x68 (uses at +0x08, weak count at +0x0C), then destroys the member at
// +0x10.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_0000000140C276D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Member_0000000140C276D0
{
    char aUnk00[0x50];
    void* pShared;                          // 0x50
    RefCount_0000000140C276D0* pRef;        // 0x58
};

void sub_0000000140C278A0(Member_0000000140C276D0* pMember);   // 0x0000000140C278A0

struct Object_0000000140C276D0
{
    char aUnk00[0x10];
    Member_0000000140C276D0 tMember;        // 0x10
};

// 0x0000000140C276D0
void sub_0000000140C276D0(Object_0000000140C276D0* pThis)
{
    Member_0000000140C276D0* pMember = &pThis->tMember;
    RefCount_0000000140C276D0* pRefCount = pMember->pRef;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
    sub_0000000140C278A0(pMember);
}
