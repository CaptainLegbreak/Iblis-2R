// 0x0000000140D5FA10

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001406E8250(void* pObject);   // 0x00000001406E8250
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Inner_140D5FA10
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aMember18[8];          // 0x18
};
struct Owner_140D5FA10
{
    void* pVtbl;                // 0x00
    void* pUnknown08;           // 0x08
    Inner_140D5FA10* pInner;    // 0x10
};

// 0x0000000140D5FA10
void sub_0000000140D5FA10(Owner_140D5FA10* pThis)
{
    Inner_140D5FA10* pInner = pThis->pInner;
    if (!pInner)
        return;
    sub_00000001406E8250(pInner->aMember18);
    if (pInner->nCapacity >= 0)
    {
        void* pData = pInner->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pInner->pData = 0;
    }
    GetAllocator()->Free(pInner);
}
