// Cleanup guard: when still armed, releases the interfaces of the half-built resource set and hands its memory back
// to the owner's allocator.
struct IUnknown_140A48BC0
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct Allocator_140A48BC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140A48BC0
{
    char pad00[0x10];
    Allocator_140A48BC0* pAllocator;    // 0x10
};

struct Set_140A48BC0
{
    void* p00;                          // 0x00
    IUnknown_140A48BC0* p08;            // 0x08
    IUnknown_140A48BC0* p10;            // 0x10
    IUnknown_140A48BC0* p18;            // 0x18
    IUnknown_140A48BC0* p20;            // 0x20
    IUnknown_140A48BC0* p28;            // 0x28
    IUnknown_140A48BC0* p30;            // 0x30
    IUnknown_140A48BC0* p38;            // 0x38
    void* p40;                          // 0x40
    IUnknown_140A48BC0* p48;            // 0x48
    IUnknown_140A48BC0* p50;            // 0x50
};

struct Guard_140A48BC0
{
    Owner_140A48BC0* pOwner;            // 0x00
    Set_140A48BC0** ppSet;              // 0x08
    bool bArmed;                        // 0x10
};

inline void SafeRelease_140A48BC0(IUnknown_140A48BC0*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = 0;
    }
}

// 0x0000000140A48BC0
void sub_0000000140A48BC0(Guard_140A48BC0* pThis)
{
    if (!pThis->bArmed)
        return;
    Owner_140A48BC0* pOwner = pThis->pOwner;
    Set_140A48BC0* pSet = *pThis->ppSet;
    if (!pSet)
        return;
    SafeRelease_140A48BC0(pSet->p10);
    SafeRelease_140A48BC0(pSet->p18);
    SafeRelease_140A48BC0(pSet->p20);
    SafeRelease_140A48BC0(pSet->p28);
    SafeRelease_140A48BC0(pSet->p30);
    SafeRelease_140A48BC0(pSet->p08);
    SafeRelease_140A48BC0(pSet->p38);
    SafeRelease_140A48BC0(pSet->p48);
    SafeRelease_140A48BC0(pSet->p50);
    pOwner->pAllocator->Free(pSet);
}
