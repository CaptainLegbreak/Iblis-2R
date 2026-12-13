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

struct sub_000000014074A1C0_Msg;
sub_000000014074A1C0_Msg* sub_000000014074A1C0(sub_000000014074A1C0_Msg* m);   // 0x000000014074A1C0

struct Owner_1407137D0
{
    char _unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    char _unk0x14[0x34];
    sub_000000014074A1C0_Msg* pObject;   // 0x48
};

// Sets flag 0x40, creates the 0x70-byte object at +0x48 when there is none yet, and returns it.
// 0x00000001407137D0
sub_000000014074A1C0_Msg* sub_00000001407137D0(Owner_1407137D0* pOwner)
{
    pOwner->dwFlags |= 0x40;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x70, 0x10);
        pOwner->pObject = pMemory ? sub_000000014074A1C0((sub_000000014074A1C0_Msg*)pMemory) : nullptr;
    }
    return pOwner->pObject;
}
