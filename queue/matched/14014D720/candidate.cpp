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
extern void* g_0000000141DEBD28;   // 0x0000000141DEBD28
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_000000014014AAA0(bool bFirst, bool bSecond, void* pThird, bool bFourth);   // 0x000000014014AAA0

// 0x000000014014D720
bool sub_000000014014D720(bool bMode)
{
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
    bool bOn = true;
    g_0000000141DEBD28 = nullptr;
    sub_000000014014AAA0(bMode, bOn, nullptr, bOn);
    return true;
}
