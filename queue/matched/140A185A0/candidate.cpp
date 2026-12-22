struct Unknown_140A185A0
{
    virtual long QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct Device_140A185A0 : Unknown_140A185A0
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

struct Resources_140A185A0
{
    Device_140A185A0* pDevice;              // 0x00
    void* p08;                              // 0x08
    Unknown_140A185A0* p10;                 // 0x10
    Unknown_140A185A0* p18;                 // 0x18
    Unknown_140A185A0* p20;                 // 0x20
    Unknown_140A185A0* p28;                 // 0x28
    void* p30;                              // 0x30
    bool bActive;                           // 0x38
};

// Clears the device state if active, then releases every interface.
// 0x0000000140A185A0
void sub_0000000140A185A0(void* pThis, Resources_140A185A0* pResources)
{
    Device_140A185A0* pDevice = pResources->pDevice;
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
