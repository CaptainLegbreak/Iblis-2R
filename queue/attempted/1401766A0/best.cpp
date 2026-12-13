// Frees the pending buffer and clears its handle (as 0x140174090 does), resets the counter at 0x141EDAEA4,
// passes the current mode on to 0x14017FEB0 and posts event 8.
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
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_000000014017FEB0(int); // 0x14017FEB0
void sub_00000001400A1070(int, int); // 0x1400A1070

// 0x00000001401766A0
bool sub_00000001401766A0()
{
    if (g_0000000141EDAFB0)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFB0 = nullptr;
    }
    g_0000000141EDAEA4 = 0;
    sub_000000014017FEB0(g_0000000141EDAF5C);
    sub_00000001400A1070(8, 0);
    return true;
}
