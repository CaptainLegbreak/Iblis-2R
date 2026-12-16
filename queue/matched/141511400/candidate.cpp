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

struct SubMessage_141511400;
struct D2Message1415153F0Strc;
void* sub_00000001415153F0(D2Message1415153F0Strc* pMessage);   // 0x00000001415153F0

struct Message_141511400
{
    char pad00[0x30];
    unsigned int dwHasBits;                         // 0x30
    char pad34[0x58 - 0x34];
    SubMessage_141511400* pSubMessage;       // 0x58
};

// 0x0000000141511400
SubMessage_141511400* sub_0000000141511400(Message_141511400* pThis)
{
    pThis->dwHasBits |= 0x10;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x50, 0x10);
        pThis->pSubMessage = pMemory ? static_cast<SubMessage_141511400*>(sub_00000001415153F0(static_cast<D2Message1415153F0Strc*>(pMemory))) : nullptr;
    }
    return pThis->pSubMessage;
}
