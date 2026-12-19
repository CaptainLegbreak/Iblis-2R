struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Handle_140CA6880
{
    void* p0;
    void* p8;
};

struct Result_140CA6880
{
    int nCode;
    int nDetail;
    Result_140CA6880(const Result_140CA6880& tOther);
};

struct IDevice_140CA6880;

struct IFactory_140CA6880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(IDevice_140CA6880* pDevice);
};

struct IDevice_140CA6880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Result_140CA6880 Release(Handle_140CA6880 tHandle);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual IFactory_140CA6880* GetFactory();
};

struct Buffer_140CA6880
{
    void* pData;
    unsigned long long nSize;
};

struct Owner_140CA6880
{
    void* pVtbl;                        // 0x00
    IDevice_140CA6880* pDevice;         // 0x08
    int n10;                            // 0x10
    Buffer_140CA6880 tFirst;            // 0x18
    Buffer_140CA6880 tSecond;           // 0x28
    Handle_140CA6880 tHandle;           // 0x38

    void Shutdown();
};

inline void FreeBuffer_140CA6880(Buffer_140CA6880& tBuffer)
{
    if (tBuffer.pData)
    {
        sub_0000000140BB4BD0()->Free(tBuffer.pData);
        tBuffer.pData = nullptr;
        tBuffer.nSize = 0;
    }
}

// Releases the handle, destroys the device through its factory and frees both buffers.
// 0x0000000140CA6880
void Owner_140CA6880::Shutdown()
{
    if (tHandle.p0)
    {
        pDevice->Release(tHandle);
        tHandle = Handle_140CA6880();
    }
    if (IDevice_140CA6880* p = pDevice)
    {
        p->GetFactory()->Destroy(p);
        n10 = 0;
        pDevice = nullptr;
    }
    FreeBuffer_140CA6880(tSecond);
    FreeBuffer_140CA6880(tFirst);
}
