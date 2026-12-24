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
    virtual void CopyTo(void* pWhere);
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

// Copies a payload into another slot, keeping suitable small payloads inline.
// 0x00000001407659D0
unsigned long long* sub_00000001407659D0(unsigned long long* pTo,const unsigned long long* pFrom) {
    if(pFrom!=pTo) {
        Slot_14007FF80* pThis=(Slot_14007FF80*)pTo;
        IPayload_14007FF80* pOld=pThis->Get();
        if(pOld) { pOld->Destroy(0); sub_000000014005EF70((Tagged14005F1C0*)pThis); }
        IPayload_14007FF80* pObject=((Slot_14007FF80*)pFrom)->Get();
        if(pObject) {
            PayloadInfo_14007FF80 tInfo;
            pObject->GetInfo(&tInfo);
            const size_t& nSize=tInfo.nSize;
            void* pWhere;
            if(tInfo.bInline && nSize<=0x28 && tInfo.nAlign<=8) pWhere=pThis;
            else pWhere=AllocPayload_14007FF80(nSize);
            if(pWhere!=pThis) pThis->nValue=(unsigned long long)pWhere|1;
            pObject->CopyTo(pWhere);
        }
    }
    return pTo;
}

