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

struct TypeInfo_14050DEF0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct IHolder_14050DEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetInfo(TypeInfo_14050DEF0* pInfo);
    virtual void Slot3();
    virtual void CopyTo(void* pDest);
};

union Storage_14050DEF0
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};

// Copy-constructs a type-erased value: the held object goes inline when it fits 0x48 bytes at 8-byte alignment,
// otherwise into a 16-byte aligned heap block tagged with bit 0. An empty source leaves the copy empty.
// 0x000000014050DEF0
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther)
{
    pThis->nTagged = 1;
    IHolder_14050DEF0* pSource = (IHolder_14050DEF0*)pOther;
    if (pOther->aBuffer[0] & 1)
    {
        pSource = (IHolder_14050DEF0*)(pOther->nTagged & ~1ull);
        if (!pSource)
            return pThis;
    }
    TypeInfo_14050DEF0 tInfo;
    pSource->GetInfo(&tInfo);
    const unsigned long long nSize = tInfo.nSize;
    void* pDest;
    if (tInfo.bInline && nSize <= 0x48 && tInfo.nAlign <= 8)
    {
        pDest = pThis;
    }
    else
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pDest = pfnAlloc(pAllocator, nSize, 0x10);
        if (pDest != pThis)
            pThis->nTagged = (unsigned long long)pDest | 1;
    }
    pSource->CopyTo(pDest);
    return pThis;
}
