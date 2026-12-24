// Ported by tools/clone_port.py from the verified 0x00000001400660D0 (sub_00000001400660D0): the same code once relocations are masked.
typedef unsigned long long size_t;

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct PayloadInfo_14007FF80
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

// Moves the other payload's object into the empty slot pTo: takes over its heap pointer when it has one that cannot
// live in the slot, or when the object cannot be moved; otherwise moves it in place and destroys the source.
// 0x000000014092A4E0
unsigned long long* sub_000000014092A4E0(unsigned long long* pTo, const unsigned long long* pFrom)
// iblis: differs it returns pTo; the callers seen so far ignore it
{
    *pTo = 1;
    Slot_14007FF80* pThis = (Slot_14007FF80*)pTo;
    Slot_14007FF80* pOther = (Slot_14007FF80*)pFrom;
    IPayload_14007FF80* pObject = pOther->Get();
    if (pObject)
    {

        PayloadInfo_14007FF80 tInfo;
        pObject->GetInfo(&tInfo);
        if (tInfo.bInline)
        {
            const size_t& nSize = tInfo.nSize;
            const size_t& nAlign = tInfo.nAlign;
            if (nSize <= 0x28 && nAlign <= 8 || !(pOther->nValue & 1))
            {
                void* pWhere;
                if (nSize <= 0x28 && nAlign <= 8)
                    pWhere = pThis;
                else
                    pWhere = AllocPayload_14007FF80(nSize);
                if (pWhere != pThis)
                    pThis->nValue = (unsigned long long)pWhere | 1;
                pObject->MoveTo(pWhere);
                IPayload_14007FF80* pOld = pOther->Get();
                if (pOld)
                {
                    pOld->Destroy(0);
                    sub_000000014005EF70((Tagged14005F1C0*)pOther);
                }
                return pTo;
            }
        }
        pThis->nValue = (unsigned long long)pOther->Get() | 1;
        pOther->nValue = 1;
    }
    return pTo;
}

