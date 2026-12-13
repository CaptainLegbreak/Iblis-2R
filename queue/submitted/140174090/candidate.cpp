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
extern void* g_0000000141EDAFB0;   // 0x0000000141EDAFB0
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680

// 0x0000000140174090
void sub_0000000140174090(void* pUnused)
{
    if (g_0000000141EDAFB0)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFB0 = nullptr;
    }
}
