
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

// The inlined global allocator getter: installs the default allocator on first use.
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

struct Message_140C82A50
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[0x80 - 0x14];
    sub_000000014074A1C0_Msg* pChild;       // 0x80
};

// Protobuf mutable getter: marks field bit 11 present and creates the child message on first use.
// 0x0000000140C82A50
sub_000000014074A1C0_Msg* sub_0000000140C82A50(Message_140C82A50* pThis)
{
    pThis->aHasBits[0] |= 0x800;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x70, 16);
        pThis->pChild = pMemory ? sub_000000014074A1C0((sub_000000014074A1C0_Msg*)pMemory) : nullptr;
    }
    return pThis->pChild;
}
