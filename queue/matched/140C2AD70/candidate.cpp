struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Handle_140C2AD70
{
    void* p0;
    void* p8;
};

struct Result_140C2AD70
{
    int nCode;
    int nDetail;
    Result_140C2AD70(const Result_140C2AD70& tOther);
};

struct IDevice_140C2AD70;

struct IFactory_140C2AD70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(IDevice_140C2AD70* pDevice);
};

struct IDevice_140C2AD70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Result_140C2AD70 Release(Handle_140C2AD70 tHandle);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual IFactory_140C2AD70* GetFactory();
};

struct Buffer_140C2AD70
{
    void* pData;
    unsigned long long nSize;
};

struct Owner_140C2AD70
{
    void* pVtbl;                        // 0x00
    IDevice_140C2AD70* pDevice;         // 0x08
    int n10;                            // 0x10
    Buffer_140C2AD70 tFirst;            // 0x18
    Buffer_140C2AD70 tSecond;           // 0x28
    Handle_140C2AD70 tHandle;           // 0x38

    void Shutdown();
};

inline void FreeBuffer_140C2AD70(Buffer_140C2AD70& tBuffer)
{
    if (tBuffer.pData)
    {
        sub_0000000140B3AC60()->Free(tBuffer.pData);
        tBuffer.pData = nullptr;
        tBuffer.nSize = 0;
    }
}

// Releases the handle, destroys the device through its factory and frees both buffers.
// 0x0000000140C2AD70
void Owner_140C2AD70::Shutdown()
{
    if (tHandle.p0)
    {
        pDevice->Release(tHandle);
        tHandle = Handle_140C2AD70();
    }
    if (IDevice_140C2AD70* p = pDevice)
    {
        p->GetFactory()->Destroy(p);
        n10 = 0;
        pDevice = nullptr;
    }
    FreeBuffer_140C2AD70(tSecond);
    FreeBuffer_140C2AD70(tFirst);
}
