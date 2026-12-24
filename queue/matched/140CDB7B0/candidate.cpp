// 0x0000000140CDB7B0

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140678620(void* pObject);   // 0x0000000140678620
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Inner_140CDB7B0
{
    void* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
    char aMember18[8];          // 0x18
};
struct Owner_140CDB7B0
{
    void* pVtbl;                // 0x00
    void* pUnknown08;           // 0x08
    Inner_140CDB7B0* pInner;    // 0x10
};

// 0x0000000140CDB7B0
void sub_0000000140CDB7B0(Owner_140CDB7B0* pThis)
{
    Inner_140CDB7B0* pInner = pThis->pInner;
    if (!pInner)
        return;
    sub_0000000140678620(pInner->aMember18);
    if (pInner->nCapacity >= 0)
    {
        void* pData = pInner->pData;
        sub_0000000140B3AC60()->Free(pData);
        pInner->pData = 0;
    }
    GetAllocator()->Free(pInner);
}
