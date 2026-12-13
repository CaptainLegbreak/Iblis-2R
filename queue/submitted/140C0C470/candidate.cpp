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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct sub_00000001411976D0_Msg;
sub_00000001411976D0_Msg* sub_00000001411976D0(sub_00000001411976D0_Msg* pMemory);   // 0x00000001411976D0

struct Owner_140C0C470
{
    char pad00[0x10];
    unsigned int nFlags;           // 0x10
    char pad14[0x0C];
    sub_00000001411976D0_Msg* pChild;   // 0x20
};

// Marks the owner (flag 2) and returns its 0x60-byte message, creating it on first use.
// 0x0000000140C0C470
sub_00000001411976D0_Msg* sub_0000000140C0C470(Owner_140C0C470* pOwner)
{
    pOwner->nFlags |= 2;
    if (!pOwner->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
        pOwner->pChild = pMemory ? sub_00000001411976D0((sub_00000001411976D0_Msg*)pMemory) : 0;
    }
    return pOwner->pChild;
}
