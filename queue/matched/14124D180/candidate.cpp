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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern char g_00000001417E5900[];   // 0x00000001417E5900
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Value_14124D180
{
    virtual void Delete(int nFlags);
};

struct Message_14124D180
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    void* p10;                              // 0x10
    Value_14124D180* pValue;                // 0x18
    int nCase;                              // 0x20
};

// Deleting destructor of a message with a one-of field: deletes the held message when the case is 2, clears the
// case, destroys the metadata, drops to the base vtable, and with bit 0 of the flags returns the message to the
// default allocator.
// 0x000000014124D180
Message_14124D180* sub_000000014124D180(Message_14124D180* pThis, unsigned nFlags)
{
    pThis->pVtbl = g_00000001417E5900;
    if (pThis->nCase != 0)
    {
        if (pThis->nCase == 2 && pThis->pValue)
            pThis->pValue->Delete(1);
        pThis->nCase = 0;
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
