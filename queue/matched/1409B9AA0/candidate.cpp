struct Releasable_1409B9AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Element_1409B9AA0
{
    char aData[0x110];

    ~Element_1409B9AA0();                   // 0x0000000140063C80
};

struct Set_1409B9AA0
{
    char pad000[0x08];
    char aResources[0x90];                  // 0x008
    Releasable_1409B9AA0* p98;              // 0x098
    char pad0A0[0x04];
    unsigned int nTargets;                  // 0x0A4
    Element_1409B9AA0 aTargets[3];          // 0x0A8

    Releasable_1409B9AA0*& View(unsigned int i) { return *reinterpret_cast<Releasable_1409B9AA0**>(reinterpret_cast<char*>(this) + 0x1B0 + i * 0x110ull); }
};

struct Allocator_1409B9AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Device_1409B8DE0;
struct Set_1409B8DE0;
void sub_00000001409B8DE0(Device_1409B8DE0* pDevice, Set_1409B8DE0* pSet);   // 0x00000001409B8DE0
struct Resources_1409A5990;
void sub_00000001409A5990(void* pUnused, Resources_1409A5990* pEntry);   // 0x00000001409A5990

struct Device_1409B9AA0
{
    char pad000[0x10];
    Allocator_1409B9AA0* pAllocator;        // 0x010
    char pad018[0x58];
    void* p70;                              // 0x070
};

struct Guard_1409B9AA0
{
    Device_1409B9AA0* pDevice;              // 0x00
    Set_1409B9AA0** ppSet;                  // 0x08
    bool bEngaged;                          // 0x10
};

// Destroys the guarded set of targets while the guard is engaged: gives its resources back, destroys the targets in
// place and frees the memory.
// 0x00000001409B9AA0
void sub_00000001409B9AA0(Guard_1409B9AA0* pGuard)
{
    if (!pGuard->bEngaged)
        return;
    Device_1409B9AA0* pDevice = pGuard->pDevice;
    Set_1409B9AA0* pSet = *pGuard->ppSet;
    if (!pSet)
        return;
    sub_00000001409B8DE0((Device_1409B8DE0*)pDevice, (Set_1409B8DE0*)pSet);
    if (pDevice->p70)
    {
        for (unsigned int i = 0; i < pSet->nTargets; ++i)
        {
            Releasable_1409B9AA0*& p = pSet->View(i);
            if (p)
            {
                p->Release();
                p = nullptr;
            }
        }
        if (pSet->p98)
        {
            pSet->p98->Release();
            pSet->p98 = nullptr;
        }
    }
    else
    {
        sub_00000001409A5990(nullptr, (Resources_1409A5990*)pSet->aResources);
    }
    Allocator_1409B9AA0* pAllocator = pDevice->pAllocator;
    pSet->~Set_1409B9AA0();
    pAllocator->Free(pSet);
}
