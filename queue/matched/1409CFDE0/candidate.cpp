// A COM object: Release is the third slot.
struct IUnknown_1409CFDE0
{
    virtual long QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

template <class T>
inline void SafeRelease_1409CFDE0(T*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = nullptr;
    }
}

struct IAllocator_1409CFDE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// The native objects behind one resource.
struct Resource_1409CFDE0
{
    char a00[8];
    IUnknown_1409CFDE0* pHeap;          // 0x08
    IUnknown_1409CFDE0* p10;            // 0x10
    IUnknown_1409CFDE0* p18;            // 0x18
    IUnknown_1409CFDE0* p20;            // 0x20
    IUnknown_1409CFDE0* p28;            // 0x28
    IUnknown_1409CFDE0* p30;            // 0x30
    IUnknown_1409CFDE0* p38;            // 0x38
    char a40[8];
    IUnknown_1409CFDE0* p48;            // 0x48
    IUnknown_1409CFDE0* p50;            // 0x50
};

struct Device_1409CFDE0
{
    char a00[0x10];
    IAllocator_1409CFDE0* pAllocator;   // 0x10
};

// Releases every native object of the resource and frees it.
// 0x00000001409CFDE0
void sub_00000001409CFDE0(Device_1409CFDE0* pDevice, Resource_1409CFDE0* pResource)
{
    if (!pResource)
        return;
    SafeRelease_1409CFDE0(pResource->p10);
    SafeRelease_1409CFDE0(pResource->p18);
    SafeRelease_1409CFDE0(pResource->p20);
    SafeRelease_1409CFDE0(pResource->p28);
    SafeRelease_1409CFDE0(pResource->p30);
    SafeRelease_1409CFDE0(pResource->pHeap);
    SafeRelease_1409CFDE0(pResource->p38);
    SafeRelease_1409CFDE0(pResource->p48);
    SafeRelease_1409CFDE0(pResource->p50);
    pDevice->pAllocator->Free(pResource);
}
