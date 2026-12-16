// Marks the child field present and creates it on first use (an empty 0x20-byte message from the default allocator).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141749D18[];   // 0x0000000141749D18

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Child_140719BE0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

inline Child_140719BE0* Construct(void* pMemory)
{
    Child_140719BE0* pChild = static_cast<Child_140719BE0*>(pMemory);
    pChild->pVtbl = (void**)g_0000000141749D18;
    pChild->p08 = nullptr;
    pChild->p10 = nullptr;
    pChild->p18 = nullptr;
    return pChild;
}

struct Message_140719BE0
{
    char pad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[0x18 - 0x14];
    Child_140719BE0* pChild;                // 0x18
};

// 0x0000000140719BE0
Child_140719BE0* sub_0000000140719BE0(Message_140719BE0* pThis)
{
    pThis->nHasBits |= 1;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
        pThis->pChild = pMemory ? Construct(pMemory) : nullptr;
    }
    return pThis->pChild;
}
