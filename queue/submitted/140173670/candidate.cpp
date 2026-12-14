struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDAFB8;   // 0x0000000141EDAFB8
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void* sub_0000000140172100();   // 0x0000000140172100

void sub_0000000140172B80();   // 0x0000000140172B80
typedef void (*Callback_1401735E0)();
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250

// Closes the open panel with id 0x152: registers the close callback, sets the closing flag,
// frees the pending buffer and resets the related state.
// 0x0000000140173670
bool sub_0000000140173670(void* pUnused)
{
    if (sub_0000000140172100())
    {
        sub_0000000140138340(sub_0000000140172100(), 0x152, sub_0000000140172B80);
        g_0000000141EDAEA0 = true;
        sub_0000000140138250(sub_0000000140172B80);
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFB8 = nullptr;
    }
    return true;
}
