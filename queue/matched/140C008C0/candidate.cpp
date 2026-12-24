struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_00000001416A4EF0[];   // 0x00000001416A4EF0
extern const char g_00000001416A4FD0[];   // 0x00000001416A4FD0
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Service_140C008C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Release(int nHandle);
};
struct Interface;
extern Interface* g_0000000141DCCFC0;   // 0x0000000141DCCFC0

struct Element_0000000140C04D70;
void sub_0000000140C04D70(Element_0000000140C04D70* pFirst, Element_0000000140C04D70* pLast);   // 0x0000000140C04D70
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Object_140C00A70;
void sub_0000000140C00A70(Object_140C00A70* pThis);   // 0x0000000140C00A70
struct Writer1402DD0C0;
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter);   // 0x00000001402DD0C0
struct Optional_140B90100;
void sub_0000000140B90100(Optional_140B90100* pOptional);   // 0x0000000140B90100

struct Buffer_140C008C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Held_140C008C0
{
    virtual void Destroy(unsigned int nFlags);
};

// A pointer whose bit 0 says that the value was made on the heap; otherwise the value sits in place.
union Tagged_140C008C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Held_140C008C0* Get() { return bHeap ? (Held_140C008C0*)(nValue & ~1ull) : (Held_140C008C0*)this; }
};

struct Owner_140C008C0
{
    char unk0[0x508230];
    void* p508230;                          // 0x508230
};

struct VbTable_140C008C0
{
    int nSelf;
    int nVirtualBase;                       // offset of the virtual base from the vbptr
};

struct Object_140C008C0
{
    const void* pVtbl;                      // 0x000
    char t008[0x60 - 0x8];                  // 0x008
    Owner_140C008C0* pOwner;                // 0x060
    char unk068[0x70 - 0x68];
    VbTable_140C008C0* pVbTable;            // 0x070
    char t078[0xE0 - 0x78];                 // 0x078
    const void* pStreamVtbl;                // 0x0E0
    char unk0E8[0xF8 - 0xE8];
    int nHandle;                            // 0x0F8
    char unk0FC[0x100 - 0xFC];
    char t100[0x5A8 - 0x100];               // 0x100
    Buffer_140C008C0 t5A8;                  // 0x5A8
    char unk5C0[0x5D8 - 0x5C0];
    Buffer_140C008C0 t5D8;                  // 0x5D8
    char unk5F0[0x630 - 0x5F0];
    Tagged_140C008C0 t630;                  // 0x630
    char unk638[0x668 - 0x638];
    Buffer_140C008C0 t668;                  // 0x668
};

// Stands for the compiler's scalar deleting destructor: gives the handle back, clears the owner's pointer to it,
// destroys the members in reverse order, then the bases, and frees the object when bit 0 of the flags is set.
// 0x0000000140C008C0
Object_140C008C0* sub_0000000140C008C0(Object_140C008C0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416A4EF0;
    if (pThis->nHandle)
    {
        if (g_0000000141DCCFC0)
            reinterpret_cast<Service_140C008C0*>(g_0000000141DCCFC0)->Release(pThis->nHandle);
        pThis->nHandle = 0;
    }
    if (pThis->pOwner)
        pThis->pOwner->p508230 = 0;
    sub_0000000140C04D70((Element_0000000140C04D70*)pThis->t668.pData, (Element_0000000140C04D70*)(pThis->t668.pData + pThis->t668.nSize * 0x470));
    if (pThis->t668.nCapacity >= 0)
    {
        void* pMemory = pThis->t668.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->t668.pData = 0;
    }
    Held_140C008C0* pHeld = pThis->t630.Get();
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70((Tagged14005F1C0*)&pThis->t630);
    }
    pThis->t5D8.Free();
    pThis->t5A8.Free();
    sub_0000000140C00A70((Object_140C00A70*)pThis->t100);
    sub_00000001402DD0C0((Writer1402DD0C0*)pThis->t078);
    *(const void**)((char*)pThis + pThis->pVbTable->nVirtualBase + 0x70) = g_0000000141645B18;
    pThis->pStreamVtbl = g_0000000141645A60;
    pThis->pVtbl = g_00000001416A4FD0;
    sub_0000000140B90100((Optional_140B90100*)pThis->t008);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        pAllocator->Free(pThis);
    }
    return pThis;
}
