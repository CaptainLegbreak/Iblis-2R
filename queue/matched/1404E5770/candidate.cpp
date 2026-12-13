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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct sub_000000014073F6D0_Object;
sub_000000014073F6D0_Object* sub_000000014073F6D0(void* pMemory);   // 0x000000014073F6D0

struct Message_1404E5770
{
    char pad00[0x10];
    unsigned int nHasBits;                    // 0x10
    char pad14[0x28 - 0x14];
    sub_000000014073F6D0_Object* pChild;      // 0x28
};

// Marks the child field present and creates it on first use.
// 0x00000001404E5770
sub_000000014073F6D0_Object* sub_00000001404E5770(Message_1404E5770* pThis)
{
    pThis->nHasBits |= 4;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
        pThis->pChild = pMemory ? sub_000000014073F6D0(pMemory) : nullptr;
    }
    return pThis->pChild;
}
