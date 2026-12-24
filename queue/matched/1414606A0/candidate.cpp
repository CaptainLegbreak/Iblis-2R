// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
#include <new>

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct SubMessage_1414606A0;
struct Object_00000001414856B0
{
    Object_00000001414856B0();   // 0x00000001414856B0
};

struct Message_1414606A0
{
    char pad00[0x30];
    unsigned int dwHasBits;                         // 0x30
    char pad34[0x48 - 0x34];
    SubMessage_1414606A0* pSubMessage;       // 0x48
};

// 0x00000001414606A0
SubMessage_1414606A0* sub_00000001414606A0(Message_1414606A0* pThis)
{
    pThis->dwHasBits |= 4;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x50, 0x10);
        pThis->pSubMessage = pMemory ? static_cast<SubMessage_1414606A0*>(((void*)new (pMemory) Object_00000001414856B0())) : nullptr;
    }
    return pThis->pSubMessage;
}
