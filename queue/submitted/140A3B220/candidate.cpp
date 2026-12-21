struct IUnknown_140A3B220
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct IFreer_140A3B220
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* pMemory, void* pContext);
};

extern char g_0000000141769838[];   // 0x0000000141769838

struct Resources_140A3B220
{
    IUnknown_140A3B220* p00;            // 0x00
    IUnknown_140A3B220* p08;            // 0x08
    IUnknown_140A3B220* p10;            // 0x10
    IUnknown_140A3B220* p18;            // 0x18
    void* pMemory;                      // 0x20
    IUnknown_140A3B220* p28;            // 0x28
    IUnknown_140A3B220* p30;            // 0x30
    IUnknown_140A3B220* p38;            // 0x38
    IUnknown_140A3B220* p40;            // 0x40
    void* pContext;                     // 0x48
    IUnknown_140A3B220* p50;            // 0x50
    char pad58[8];                      // 0x58
    IFreer_140A3B220* pFreer;           // 0x60
    const char* p68;                    // 0x68
    const char* p70;                    // 0x70
};

inline void SafeRelease_140A3B220(IUnknown_140A3B220*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = 0;
    }
}

// Releases the held interfaces, hands the memory block back to its freer and resets the two name pointers.
// 0x0000000140A3B220
void sub_0000000140A3B220(Resources_140A3B220* pThis)
{
    SafeRelease_140A3B220(pThis->p50);
    SafeRelease_140A3B220(pThis->p00);
    SafeRelease_140A3B220(pThis->p08);
    SafeRelease_140A3B220(pThis->p10);
    SafeRelease_140A3B220(pThis->p18);
    SafeRelease_140A3B220(pThis->p28);
    SafeRelease_140A3B220(pThis->p30);
    SafeRelease_140A3B220(pThis->p38);
    SafeRelease_140A3B220(pThis->p40);
    if (pThis->pFreer)
        pThis->pFreer->Free(pThis->pMemory, pThis->pContext);
    pThis->p70 = g_0000000141769838;
    pThis->p68 = g_0000000141769838;
}
