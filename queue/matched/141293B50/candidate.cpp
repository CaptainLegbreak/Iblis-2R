// iblis: std:c++17
// Copy-constructs a record of a name, a small-buffer polymorphic payload, a weakly held object locked into a strong
// reference, and an int. The payload is cloned in place when it fits the 0x28-byte slot, otherwise onto the heap.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

typedef unsigned long long size_t;

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct PayloadInfo_141293B50
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_141293B50
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_141293B50* pInfo);
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere);
};

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_141293B50
{
    unsigned long long nValue;
    char aBuffer[0x20];

    IPayload_141293B50* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (IPayload_141293B50*)(nValue & ~1ull) : (IPayload_141293B50*)this;
    }
};

struct RefCount_141293B50
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Record_141293B50
{
    String_1400357E0 strName;               // 0x00
    char aUnk0x18[0x10];
    Slot_141293B50 tPayload;                // 0x28
    void* pObject;                          // 0x50
    RefCount_141293B50* pRep;               // 0x58
    int nValue;                             // 0x60
};

// 0x0000000141293B50
Record_141293B50* sub_0000000141293B50(Record_141293B50* pThis, const Record_141293B50* pOther)
{
    sub_000000014005CDB0(&pThis->strName, pOther->strName.pData, pOther->strName.nSize);

    pThis->tPayload.nValue = 1;
    if (IPayload_141293B50* pSource = pOther->tPayload.Get())
    {
        PayloadInfo_141293B50 tInfo;
        pSource->GetInfo(&tInfo);
        size_t nSize = tInfo.nSize;
        void* pWhere;
        if (tInfo.bInline && nSize <= 0x28 && tInfo.nAlign <= 8)
            pWhere = &pThis->tPayload;
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pWhere = pAllocator->Allocate(nSize, 16);
            if (pWhere != &pThis->tPayload)
                pThis->tPayload.nValue = (unsigned long long)pWhere | 1;
        }
        pSource->CopyTo(pWhere);
    }

    pThis->pObject = pOther->pObject;
    RefCount_141293B50* pRep = pOther->pRep;
    pThis->pRep = pRep;
    if (pRep)
    {
        long nCount = pRep->nUses;
        for (;;)
        {
            if (nCount == 0)
            {
                pThis->pObject = nullptr;
                break;
            }
            long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                break;
            nCount = nOld;
        }
    }
    pThis->nValue = pOther->nValue;
    return pThis;
}
