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
extern void* g_0000000141EDAF98;   // 0x0000000141EDAF98
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_000000014017A520(bool bFirst, bool bSecond, void* pThird, bool bFourth);   // 0x000000014017A520

// 0x000000014017F7D0
bool sub_000000014017F7D0(bool bMode)
{
    sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
    g_0000000141EDB0C0 = nullptr;
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
    bool bOn = true;
    g_0000000141EDAF98 = nullptr;
    sub_000000014017A520(bMode, bOn, nullptr, bOn);
    return true;
}
