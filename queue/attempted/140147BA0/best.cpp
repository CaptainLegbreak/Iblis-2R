extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern unsigned short g_0000000141DEBC38;   // 0x0000000141DEBC38
extern unsigned short g_0000000141EDAEAA;   // 0x0000000141EDAEAA
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
// The ids of the closed panels, as a fixed stack.
struct IdStack_140147BA0
{
    unsigned short aIds[10];                // 0x00
    unsigned short nCount;                  // 0x14

    void Push(const unsigned short& nId)
    {
        if (nCount < 9)
        {
            aIds[nCount] = nId;
            ++nCount;
        }
    }
};
extern IdStack_140147BA0 g_0000000141DEBD80;   // 0x0000000141DEBD80
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void* sub_0000000140067470();   // 0x0000000140067470

typedef void (*Callback_1401448C0)();
void sub_0000000140143F20();   // 0x0000000140143F20
void sub_0000000140115DC0(void* pPanel, unsigned short nId, Callback_1401448C0 pfnCallback);   // 0x0000000140115DC0
void sub_0000000140115DC0(Callback_1401448C0 pfnCallback);   // 0x0000000140115DC0
void sub_000000014014DB10(int);   // 0x000000014014DB10
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
void sub_0000000140120D50(int nId, int nMode, unsigned short nValue);   // 0x0000000140120D50

// Drops the pending buffer when 0x141DEBD60 is set; then, with no open panel, clears the state and calls
// 0x14014DB10 and 0x1400909B0(8, 0); otherwise closes the current panel (remembering up to nine ids), sets the
// closing flag unless the next id is 0xFFFF, and reports the current id through 0x140120D50.
// 0x0000000140147BA0
bool sub_0000000140147BA0(void* pUnused)
{
    if (g_0000000141DEBD60)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBD60 = nullptr;
    }
    if (!sub_0000000140067470())
    {
        g_0000000141DEBC34 = 0;
        sub_000000014014DB10(g_0000000141DEBCEC);
        sub_00000001400909B0(8, 0);
        return true;
    }
    unsigned short nId = g_0000000141DEBC38;
    { auto t_2748 = sub_0000000140067470(); sub_0000000140115DC0(t_2748, nId, sub_0000000140143F20); }
    g_0000000141DEBD80.Push(g_0000000141DEBC38);
    // non-original: the original has something here that keeps the compiler from moving memory accesses across.
    _ReadWriteBarrier();
    if (g_0000000141EDAEAA == 0xFFFF)
    {
        g_0000000141DEBC34 = 0;
    }
    else
    {
        g_0000000141DEBC30 = true;
        sub_0000000140115DC0(sub_0000000140143F20);
    }
    sub_0000000140120D50(g_0000000141DEBCEC, 1, g_0000000141DEBC38);
    return true;
}
