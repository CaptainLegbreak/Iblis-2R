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

void* sub_00000001411A45F0(void* pMemory);   // 0x00000001411A45F0

struct Owner_141199E60
{
    char _unk0x00[0x88];
    void* pValue;                                    // +0x88
    int nValueCase;                                  // +0x90
};

// Mutable getter for oneof case 110: switches the oneof to it and allocates the 0x58-byte message the first time.
// 0x0000000141199E60
void* sub_0000000141199E60(Owner_141199E60* pOwner)
{
    if (pOwner->nValueCase != 110)
    {
        pOwner->nValueCase = 110;
        void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
        pOwner->pValue = pMemory ? sub_00000001411A45F0(pMemory) : nullptr;
    }
    return pOwner->pValue;
}
