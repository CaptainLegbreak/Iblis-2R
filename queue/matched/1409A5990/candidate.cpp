struct Unknown_1409A5990
{
    virtual long QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct Device_1409A5990 : Unknown_1409A5990
{
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetState(void* pFirst, void* pSecond);   // 0x50
};

template <typename T> inline void SafeRelease(T*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = nullptr;
    }
}

struct Resources_1409A5990
{
    Device_1409A5990* pDevice;              // 0x00
    void* p08;                              // 0x08
    Unknown_1409A5990* p10;                 // 0x10
    Unknown_1409A5990* p18;                 // 0x18
    Unknown_1409A5990* p20;                 // 0x20
    Unknown_1409A5990* p28;                 // 0x28
    void* p30;                              // 0x30
    bool bActive;                           // 0x38
};

// Clears the device state if active, then releases every interface.
// 0x00000001409A5990
void sub_00000001409A5990(void* pThis, Resources_1409A5990* pResources)
{
    Device_1409A5990* pDevice = pResources->pDevice;
    [&]() -> void
    {
        if (pResources->bActive)
        {
            if (pDevice)
                pDevice->SetState(nullptr, nullptr);
        }
        SafeRelease(pResources->p10);
        SafeRelease(pResources->p18);
        SafeRelease(pResources->p20);
        SafeRelease(pResources->p28);
        SafeRelease(pResources->pDevice);
    }();
}
