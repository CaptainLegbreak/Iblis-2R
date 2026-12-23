struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
extern void* g_0000000141EDAFB8;   // 0x0000000141EDAFB8
extern void* g_0000000141EDAFC0;   // 0x0000000141EDAFC0
extern void* g_0000000141EDAFB0;   // 0x0000000141EDAFB0
extern void* g_0000000141EDAFD0;   // 0x0000000141EDAFD0
extern void* g_0000000141EDAF98[];   // 0x0000000141EDAF98
extern void* g_0000000141EDAFA0;   // 0x0000000141EDAFA0
extern void* g_0000000141EDAFA8;   // 0x0000000141EDAFA8
extern void* g_0000000141EDAFC8;   // 0x0000000141EDAFC8

// Frees the pending text and clears the context's value, when the handle is set.
static __forceinline void Drop(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        pHandle = nullptr;
    }
}

// Drops the pending text of each of the vendor window's eight handles.
// 0x0000000140175230
void sub_0000000140175230()
{
    Drop(g_0000000141EDAFB8);
    Drop(g_0000000141EDAFC0);
    Drop(g_0000000141EDAFB0);
    Drop(g_0000000141EDAFD0);
    Drop((*(void**)g_0000000141EDAF98));
    Drop(g_0000000141EDAFA0);
    Drop(g_0000000141EDAFA8);
    Drop(g_0000000141EDAFC8);
}
