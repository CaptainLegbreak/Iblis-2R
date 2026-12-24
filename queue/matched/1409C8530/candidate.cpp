struct IUnknown_1409C8530
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct IFreer_1409C8530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* pMemory, void* pContext);
};

extern char g_000000014167C600[];   // 0x000000014167C600

struct Resources_1409C8530
{
    IUnknown_1409C8530* p00;            // 0x00
    IUnknown_1409C8530* p08;            // 0x08
    IUnknown_1409C8530* p10;            // 0x10
    IUnknown_1409C8530* p18;            // 0x18
    void* pMemory;                      // 0x20
    IUnknown_1409C8530* p28;            // 0x28
    IUnknown_1409C8530* p30;            // 0x30
    IUnknown_1409C8530* p38;            // 0x38
    IUnknown_1409C8530* p40;            // 0x40
    void* pContext;                     // 0x48
    IUnknown_1409C8530* p50;            // 0x50
    char pad58[8];                      // 0x58
    IFreer_1409C8530* pFreer;           // 0x60
    const char* p68;                    // 0x68
    const char* p70;                    // 0x70
};

inline void SafeRelease_1409C8530(IUnknown_1409C8530*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = 0;
    }
}

// Releases the held interfaces, hands the memory block back to its freer and resets the two name pointers.
// 0x00000001409C8530
void sub_00000001409C8530(Resources_1409C8530* pThis)
{
    SafeRelease_1409C8530(pThis->p50);
    SafeRelease_1409C8530(pThis->p00);
    SafeRelease_1409C8530(pThis->p08);
    SafeRelease_1409C8530(pThis->p10);
    SafeRelease_1409C8530(pThis->p18);
    SafeRelease_1409C8530(pThis->p28);
    SafeRelease_1409C8530(pThis->p30);
    SafeRelease_1409C8530(pThis->p38);
    SafeRelease_1409C8530(pThis->p40);
    if (pThis->pFreer)
        pThis->pFreer->Free(pThis->pMemory, pThis->pContext);
    pThis->p70 = g_000000014167C600;
    pThis->p68 = g_000000014167C600;
}
