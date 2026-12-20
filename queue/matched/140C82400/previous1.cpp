// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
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

struct Message_140C82400
{
    char pad00[0x10];
    unsigned int dwHasBits;                         // 0x10
    char pad14[0x60 - 0x14];
    sub_000000014073F6D0_Object* pSubMessage;       // 0x60
};

// 0x0000000140C82400
sub_000000014073F6D0_Object* sub_0000000140C82400(Message_140C82400* pThis)
{
    pThis->dwHasBits |= 0x20;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
        pThis->pSubMessage = pMemory ? sub_000000014073F6D0(pMemory) : nullptr;
    }
    return pThis->pSubMessage;
}
