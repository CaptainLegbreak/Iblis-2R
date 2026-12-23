struct Releasable_140A2A350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Element_140A2A350
{
    char aData[0x110];

    ~Element_140A2A350();                   // 0x000000014005F410
};

struct Set_140A2A350
{
    char pad000[0x08];
    char aResources[0x90];                  // 0x008
    Releasable_140A2A350* p98;              // 0x098
    char pad0A0[0x04];
    unsigned int nTargets;                  // 0x0A4
    Element_140A2A350 aTargets[3];          // 0x0A8

    Releasable_140A2A350*& View(unsigned int i) { return *reinterpret_cast<Releasable_140A2A350**>(reinterpret_cast<char*>(this) + 0x1B0 + i * 0x110ull); }
};

struct Allocator_140A2A350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Device_140A2B9F0;
struct Set_140A2B9F0;
void sub_0000000140A2B9F0(Device_140A2B9F0* pDevice, Set_140A2B9F0* pSet);   // 0x0000000140A2B9F0
struct Resources_140A185A0;
void sub_0000000140A185A0(void* pThis, Resources_140A185A0* pResources);   // 0x0000000140A185A0

struct Device_140A2A350
{
    char pad000[0x10];
    Allocator_140A2A350* pAllocator;        // 0x010
    char pad018[0x58];
    void* p70;                              // 0x070
};

// Destroys a set of targets: gives its resources back, destroys the targets in place and frees the memory.
// 0x0000000140A2A350
void sub_0000000140A2A350(Device_140A2A350* pDevice, Set_140A2A350* pSet)
{
    if (!pSet)
        return;
    sub_0000000140A2B9F0((Device_140A2B9F0*)pDevice, (Set_140A2B9F0*)pSet);
    if (pDevice->p70)
    {
        for (unsigned int i = 0; i < pSet->nTargets; ++i)
        {
            Releasable_140A2A350*& p = pSet->View(i);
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
        sub_0000000140A185A0(nullptr, (Resources_140A185A0*)pSet->aResources);
    }
    Allocator_140A2A350* pAllocator = pDevice->pAllocator;
    pSet->~Set_140A2A350();
    pAllocator->Free(pSet);
}
