struct Releasable_1409B7740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Element_1409B7740
{
    char aData[0x110];

    ~Element_1409B7740();                   // 0x0000000140063C80
};

struct Set_1409B7740
{
    char pad000[0x08];
    char aResources[0x90];                  // 0x008
    Releasable_1409B7740* p98;              // 0x098
    char pad0A0[0x04];
    unsigned int nTargets;                  // 0x0A4
    Element_1409B7740 aTargets[3];          // 0x0A8

    Releasable_1409B7740*& View(unsigned int i) { return *reinterpret_cast<Releasable_1409B7740**>(reinterpret_cast<char*>(this) + 0x1B0 + i * 0x110ull); }
};

struct Allocator_1409B7740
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
void sub_00000001409A5990(void* pThis, Resources_1409A5990* pResources);   // 0x00000001409A5990

struct Device_1409B7740
{
    char pad000[0x10];
    Allocator_1409B7740* pAllocator;        // 0x010
    char pad018[0x58];
    void* p70;                              // 0x070
};

// Destroys a set of targets: gives its resources back, destroys the targets in place and frees the memory.
// 0x00000001409B7740
void sub_00000001409B7740(Device_1409B7740* pDevice, Set_1409B7740* pSet)
{
    if (!pSet)
        return;
    sub_00000001409B8DE0((Device_1409B8DE0*)pDevice, (Set_1409B8DE0*)pSet);
    if (pDevice->p70)
    {
        for (unsigned int i = 0; i < pSet->nTargets; ++i)
        {
            Releasable_1409B7740*& p = pSet->View(i);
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
    Allocator_1409B7740* pAllocator = pDevice->pAllocator;
    pSet->~Set_1409B7740();
    pAllocator->Free(pSet);
}
