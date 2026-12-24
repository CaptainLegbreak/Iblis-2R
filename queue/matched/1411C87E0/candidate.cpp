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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern char g_00000001416F82D8[];   // 0x00000001416F82D8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Value_1411C87E0
{
    virtual void Delete(int nFlags);
};

struct Message_1411C87E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    void* p10;                              // 0x10
    Value_1411C87E0* pValue;                // 0x18
    int nCase;                              // 0x20
};

// Deleting destructor of a message with a one-of field: deletes the held message when the case is 2, clears the
// case, destroys the metadata, drops to the base vtable, and with bit 0 of the flags returns the message to the
// default allocator.
// 0x00000001411C87E0
Message_1411C87E0* sub_00000001411C87E0(Message_1411C87E0* pThis, unsigned nFlags)
{
    pThis->pVtbl = g_00000001416F82D8;
    if (pThis->nCase != 0)
    {
        if (pThis->nCase == 2 && pThis->pValue)
            pThis->pValue->Delete(1);
        pThis->nCase = 0;
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
