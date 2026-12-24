struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
extern void* g_0000000141DEBD48;   // 0x0000000141DEBD48
extern void* g_0000000141DEBD50;   // 0x0000000141DEBD50
extern void* g_0000000141DEBD40;   // 0x0000000141DEBD40
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
extern void* g_0000000141DEBD28[];   // 0x0000000141DEBD28
extern void* g_0000000141DEBD30;   // 0x0000000141DEBD30
extern void* g_0000000141DEBD38;   // 0x0000000141DEBD38
extern void* g_0000000141DEBD58;   // 0x0000000141DEBD58

// Frees the pending text and clears the context's value, when the handle is set.
static __forceinline void Drop(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        pHandle = nullptr;
    }
}

// Drops the pending text of each of the vendor window's eight handles.
// 0x00000001401465F0
void sub_00000001401465F0()
{
    Drop(g_0000000141DEBD48);
    Drop(g_0000000141DEBD50);
    Drop(g_0000000141DEBD40);
    Drop(g_0000000141DEBD60);
    Drop((*(void**)g_0000000141DEBD28));
    Drop(g_0000000141DEBD30);
    Drop(g_0000000141DEBD38);
    Drop(g_0000000141DEBD58);
}
