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

struct SubMessage_1414EECD0;
void* sub_0000000141513CF0(void* pMemory);   // 0x0000000141513CF0

struct Message_1414EECD0
{
    char pad00[0x30];
    unsigned int dwHasBits;                         // 0x30
    char pad34[0x48 - 0x34];
    SubMessage_1414EECD0* pSubMessage;       // 0x48
};

// 0x00000001414EECD0
SubMessage_1414EECD0* sub_00000001414EECD0(Message_1414EECD0* pThis)
{
    pThis->dwHasBits |= 4;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x50, 0x10);
        pThis->pSubMessage = pMemory ? static_cast<SubMessage_1414EECD0*>(sub_0000000141513CF0(pMemory)) : nullptr;
    }
    return pThis->pSubMessage;
}
