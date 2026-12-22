extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
extern "C" long _InterlockedDecrement(long volatile* Addend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)

struct RefCount_0000000140CA8300
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};


struct Handle_140CA7240
{
    void* pObject;
    RefCount_0000000140CA8300* pRefCount;   // 0x08
};

struct Owner_0000000140CA8300
{
    char unk0x00[0x10];
    Handle_140CA7240 tMember;           // 0x10
};

void sub_0000000140CA7240(Handle_140CA7240* pMember);   // 0x0000000140CA7240

// Closes the member at +0x10, then drops the shared reference.
// 0x0000000140CA8300
void sub_0000000140CA8300(Owner_0000000140CA8300* pThis)
{
    Handle_140CA7240* pMember = &pThis->tMember;
    sub_0000000140CA7240(pMember);
    RefCount_0000000140CA8300* pRep = pMember->pRefCount;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
