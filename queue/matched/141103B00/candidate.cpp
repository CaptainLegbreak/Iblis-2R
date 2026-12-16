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
extern const char g_00000001417CE568[];   // 0x00000001417CE568

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Repeated_141103B00
{
    const void* pVtbl;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
};

inline Repeated_141103B00* Construct_141103B00(void* pMemory)
{
    Repeated_141103B00* p = (Repeated_141103B00*)pMemory;
    p->pVtbl = g_00000001417CE568;
    p->p08 = nullptr;
    p->p10 = nullptr;
    p->p18 = nullptr;
    p->p20 = nullptr;
    p->p28 = nullptr;
    return p;
}

struct Owner_141103B00
{
    char _unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    char _unk0x14[0xC];
    Repeated_141103B00* pObject;            // 0x20
};

// Sets flag 2, creates the 0x30-byte object at +0x20 when there is none yet, and returns it.
// 0x0000000141103B00
Repeated_141103B00* sub_0000000141103B00(Owner_141103B00* pOwner)
{
    pOwner->dwFlags |= 2;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
        pOwner->pObject = pMemory ? Construct_141103B00(pMemory) : nullptr;
    }
    return pOwner->pObject;
}
