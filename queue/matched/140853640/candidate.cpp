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

struct PayloadInfo_140853640
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_140853640
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_140853640* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

inline void* AllocPayload_140853640(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_140853640
{
    unsigned long long nValue;

    IPayload_140853640* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140853640*)(nValue & ~1ull) : (IPayload_140853640*)this;
    }
};

// Moves the other payload's object into the empty slot pTo: takes over its heap pointer when it has one that cannot
// live in the slot, or when the object cannot be moved; otherwise moves it in place and destroys the source.
// 0x0000000140853640
unsigned long long* sub_0000000140853640(unsigned long long* pTo, const unsigned long long* pFrom)
// iblis: differs it returns pTo; the callers seen so far ignore it
{
    Slot_140853640* pThis = (Slot_140853640*)pTo;
    Slot_140853640* pOther = (Slot_140853640*)pFrom;
    IPayload_140853640* pObject = pOther->Get();
    if (pObject)
    {

        PayloadInfo_140853640 tInfo;
        pObject->GetInfo(&tInfo);
        if (tInfo.bInline)
        {
            const size_t& nSize = tInfo.nSize;
            const size_t& nAlign = tInfo.nAlign;
            if (nSize <= 0x108 && nAlign <= 8 || !(pOther->nValue & 1))
            {
                void* pWhere;
                if (nSize <= 0x108 && nAlign <= 8)
                    pWhere = pThis;
                else
                    pWhere = AllocPayload_140853640(nSize);
                if (pWhere != pThis)
                    pThis->nValue = (unsigned long long)pWhere | 1;
                pObject->MoveTo(pWhere);
                IPayload_140853640* pOld = pOther->Get();
                if (pOld)
                {
                    pOld->Destroy(0);
                    sub_000000014005F1C0((Tagged14005F1C0*)pOther);
                }
                return pTo;
            }
        }
        pThis->nValue = (unsigned long long)pOther->Get() | 1;
        pOther->nValue = 1;
    }
    return pTo;
}
