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

struct PayloadInfo_14007E0E0
{
    size_t nSize;                           // 0x00
    size_t nAlign;                          // 0x08
    bool bInline;                           // 0x10
};

struct IPayload_14007E0E0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007E0E0* pInfo) const;
    virtual void Unknown18();
    virtual void CopyTo(void* pWhere) const;
};

// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);

    const IPayload_14007E0E0* Get() const
    {
        return (*(const unsigned char*)&nValue & 1) ? (const IPayload_14007E0E0*)(nValue & ~1ull) : (const IPayload_14007E0E0*)this;
    }
};

// Copies the other payload's object into this slot when it fits there, otherwise onto the heap.
// 0x000000014007E0E0
Payload_1412F4B00::Payload_1412F4B00(const Payload_1412F4B00& other)
{
    nValue = 1;
    const IPayload_14007E0E0* pObject = other.Get();
    if (pObject)
    {
        PayloadInfo_14007E0E0 tInfo;
        pObject->GetInfo(&tInfo);
        size_t nSize = tInfo.nSize;
        void* pWhere;
        if (tInfo.bInline && nSize <= sizeof(Payload_1412F4B00) && tInfo.nAlign <= 8)
        {
            pWhere = this;
        }
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
            pWhere = pfnAlloc(pAllocator, nSize, 16);
        }
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        pObject->CopyTo(pWhere);
    }
}
