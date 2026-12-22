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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern unsigned short g_0000000141EDAEA8;   // 0x0000000141EDAEA8
extern unsigned short g_0000000141EDAEAA;   // 0x0000000141EDAEAA
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern void* g_0000000141EDAFD0;   // 0x0000000141EDAFD0
// The ids of the closed panels, as a fixed stack.
struct IdStack_1401767A0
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
extern IdStack_1401767A0 g_0000000141EDAFF0;   // 0x0000000141EDAFF0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void* sub_0000000140172100();   // 0x0000000140172100

typedef void (*Callback_1401735E0)();
void sub_0000000140172D20();   // 0x0000000140172D20
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250
void sub_000000014017FEB0(int);   // 0x000000014017FEB0
void sub_00000001400A1070(int, int);   // 0x00000001400A1070
void sub_000000014014AE80(int nId, int nMode, unsigned short nValue);   // 0x000000014014AE80

// Drops the pending buffer when 0x141EDAFD0 is set; then, with no open panel, clears the state and calls
// 0x14017FEB0 and 0x1400A1070(8, 0); otherwise closes the current panel (remembering up to nine ids), sets the
// closing flag unless the next id is 0xFFFF, and reports the current id through 0x14014AE80.
// 0x00000001401767A0
bool sub_00000001401767A0(void* pUnused)
{
    if (g_0000000141EDAFD0)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFD0 = nullptr;
    }
    if (!sub_0000000140172100())
    {
        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(g_0000000141EDAF5C);
        sub_00000001400A1070(8, 0);
        return true;
    }
    unsigned short nId = g_0000000141EDAEA8;
    { auto t_2748 = sub_0000000140172100(); sub_0000000140138340(t_2748, nId, sub_0000000140172D20); }
    g_0000000141EDAFF0.Push(g_0000000141EDAEA8);
    // non-original: the original has something here that keeps the compiler from moving memory accesses across.
    _ReadWriteBarrier();
    if (g_0000000141EDAEAA == 0xFFFF)
    {
        g_0000000141EDAEA4 = 0;
    }
    else
    {
        g_0000000141EDAEA0 = true;
        sub_0000000140138250(sub_0000000140172D20);
    }
    sub_000000014014AE80(g_0000000141EDAF5C, 1, g_0000000141EDAEA8);
    return true;
}
