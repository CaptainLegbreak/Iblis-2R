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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PayloadInfo_14008E110
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14008E110
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008E110* pInfo);
    virtual void MoveTo(void* pWhere);
};

inline void* AllocPayload_14008E110(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008E110
{
    unsigned long long nValue;

    IPayload_14008E110* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008E110*)(nValue & ~1ull) : (IPayload_14008E110*)this;
    }
};

// Moves the other payload's object into the empty slot pTo: takes over its heap pointer when it has one that cannot
// live in the slot, or when the object cannot be moved; otherwise moves it in place and destroys the source.
// 0x000000014008E110
unsigned long long* sub_000000014008E110(unsigned long long* pTo, const unsigned long long* pFrom)
// iblis: differs it returns pTo; the callers seen so far ignore it
{
    Slot_14008E110* pThis = (Slot_14008E110*)pTo;
    Slot_14008E110* pOther = (Slot_14008E110*)pFrom;
    IPayload_14008E110* pObject = pOther->Get();
    if (pObject)
    {

        PayloadInfo_14008E110 tInfo;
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
                    pWhere = AllocPayload_14008E110(nSize);
                if (pWhere != pThis)
                    pThis->nValue = (unsigned long long)pWhere | 1;
                pObject->MoveTo(pWhere);
                IPayload_14008E110* pOld = pOther->Get();
                if (pOld)
                {
                    pOld->Destroy(0);
                    if (pOther->nValue & 1)
                    {
                        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                        void (*pfnFree)(IAllocator_415AEB00*, void*) = pAllocator->pVtbl->Free;
                        pfnFree(pAllocator, pOther->Get());
                    }
                    pOther->nValue = 1;
                }
                return pTo;
            }
        }
        pThis->nValue = (unsigned long long)pOther->Get() | 1;
        pOther->nValue = 1;
    }
    return pTo;
}
