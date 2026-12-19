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

struct PayloadInfo_14008D6F0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14008D6F0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008D6F0* pInfo) const;
    virtual void Unknown18();
    virtual void CopyTo(void* pWhere) const;
};

// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);

    const IPayload_14008D6F0* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (const IPayload_14008D6F0*)(nValue & ~1ull) : (const IPayload_14008D6F0*)this;
    }
};

// Copies the other payload's object into this slot when it fits there, otherwise onto the heap.
// 0x000000014008D6F0
Payload_1413832F0::Payload_1413832F0(const Payload_1413832F0& other)
{
    nValue = 1;
    const IPayload_14008D6F0* pObject = other.Get();
    if (pObject)
    {
        PayloadInfo_14008D6F0 tInfo;
        pObject->GetInfo(&tInfo);
        size_t nSize = tInfo.nSize;
        void* pWhere;
        if (tInfo.bInline && nSize <= sizeof(Payload_1413832F0) && tInfo.nAlign <= 8)
        {
            pWhere = this;
        }
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
            pWhere = pfnAlloc(pAllocator, nSize, 16);
        }
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        pObject->CopyTo(pWhere);
    }
}
