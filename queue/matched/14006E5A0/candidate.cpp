struct IAllocator_415AEB00;
struct IAllocatorVtbl_14006E5A0
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_14006E5A0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Layout_14006E5A0
{
    unsigned long long nSize;       // 0x00
    unsigned long long nAlign;      // 0x08
    bool bInline;                   // 0x10
};

// The type-erased object held in a callable's storage.
class Target_14006E5A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_14006E5A0* pLayout);   // +0x10
    virtual void Slot3();
    virtual void CopyTo(void* pMemory);                  // +0x20
};

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};

// Copies the object held in the source storage into the destination storage, on the heap when it doesn't fit.
// 0x000000014006E5A0
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource)
{
    Target_14006E5A0* pTarget = (Target_14006E5A0*)pSource;
    if (*(unsigned char*)pSource & 1)
    {
        pTarget = (Target_14006E5A0*)(pSource->aWords[0] & ~1ULL);
        if (!pTarget)
            return pDest;
    }
    Layout_14006E5A0 tLayout;
    pTarget->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= 0x28 && tLayout.nAlign <= 8)
    {
        pMemory = pDest;
    }
    else
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
        pMemory = pfnAlloc(pAllocator, nSize, 0x10);
        if (pMemory != pDest)
            pDest->aWords[0] = (unsigned long long)pMemory | 1;
    }
    pTarget->CopyTo(pMemory);
    return pDest;
}
