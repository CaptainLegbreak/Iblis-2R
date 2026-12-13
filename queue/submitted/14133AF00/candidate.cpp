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

void* sub_0000000141511DB0(void* pMemory);   // 0x0000000141511DB0

struct Message_14133AF00
{
    char pad00[0x30];
    unsigned int nHasBits;                    // 0x30
    char pad34[0x50 - 0x34];
    void* pChild;      // 0x50
};

// Marks the child field present and creates it on first use.
// 0x000000014133AF00
void* sub_000000014133AF00(Message_14133AF00* pThis)
{
    pThis->nHasBits |= 8;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x90, 0x10);
        pThis->pChild = pMemory ? sub_0000000141511DB0(pMemory) : nullptr;
    }
    return pThis->pChild;
}
