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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct SubMessage_140C60CE0;
struct Object_1411A0670
{
    Object_1411A0670();   // 0x00000001411A0670
};

struct Message_140C60CE0
{
    char pad00[0x10];
    unsigned int dwHasBits;                         // 0x10
    char pad14[0x20 - 0x14];
    SubMessage_140C60CE0* pSubMessage;       // 0x20
};

// 0x0000000140C60CE0
SubMessage_140C60CE0* sub_0000000140C60CE0(Message_140C60CE0* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x50, 0x10);
        pThis->pSubMessage = pMemory ? static_cast<SubMessage_140C60CE0*>(((void*)new (pMemory) Object_1411A0670())) : nullptr;
    }
    return pThis->pSubMessage;
}
