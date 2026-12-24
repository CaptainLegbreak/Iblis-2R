// Cleanup guard: when still armed, releases the interfaces of the half-built resource set and hands its memory back
// to the owner's allocator.
struct IUnknown_1409D5ED0
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct Allocator_1409D5ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_1409D5ED0
{
    char pad00[0x10];
    Allocator_1409D5ED0* pAllocator;    // 0x10
};

struct Set_1409D5ED0
{
    void* p00;                          // 0x00
    IUnknown_1409D5ED0* p08;            // 0x08
    IUnknown_1409D5ED0* p10;            // 0x10
    IUnknown_1409D5ED0* p18;            // 0x18
    IUnknown_1409D5ED0* p20;            // 0x20
    IUnknown_1409D5ED0* p28;            // 0x28
    IUnknown_1409D5ED0* p30;            // 0x30
    IUnknown_1409D5ED0* p38;            // 0x38
    void* p40;                          // 0x40
    IUnknown_1409D5ED0* p48;            // 0x48
    IUnknown_1409D5ED0* p50;            // 0x50
};

struct Guard_1409D5ED0
{
    Owner_1409D5ED0* pOwner;            // 0x00
    Set_1409D5ED0** ppSet;              // 0x08
    bool bArmed;                        // 0x10
};

inline void SafeRelease_1409D5ED0(IUnknown_1409D5ED0*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = 0;
    }
}

// 0x00000001409D5ED0
void sub_00000001409D5ED0(Guard_1409D5ED0* pThis)
{
    if (!pThis->bArmed)
        return;
    Owner_1409D5ED0* pOwner = pThis->pOwner;
    Set_1409D5ED0* pSet = *pThis->ppSet;
    if (!pSet)
        return;
    SafeRelease_1409D5ED0(pSet->p10);
    SafeRelease_1409D5ED0(pSet->p18);
    SafeRelease_1409D5ED0(pSet->p20);
    SafeRelease_1409D5ED0(pSet->p28);
    SafeRelease_1409D5ED0(pSet->p30);
    SafeRelease_1409D5ED0(pSet->p08);
    SafeRelease_1409D5ED0(pSet->p38);
    SafeRelease_1409D5ED0(pSet->p48);
    SafeRelease_1409D5ED0(pSet->p50);
    pOwner->pAllocator->Free(pSet);
}
