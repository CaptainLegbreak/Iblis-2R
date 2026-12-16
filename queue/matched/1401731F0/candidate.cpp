// Unless busy, releases the pending buffer when the handle is set: frees it, resets the context value,
// clears the handle and the counter, then refreshes and updates panel 8. Returns false when busy.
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
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDAFC0;   // 0x0000000141EDAFC0
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_000000014017FEB0(int); // 0x14017FEB0
void sub_00000001400A1070(int, int); // 0x1400A1070

// 0x00000001401731F0
bool sub_00000001401731F0(void* pUnused)
{
    if (g_0000000141EDAEA0)
        return false;
    if (g_0000000141EDAFC0)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        g_0000000141EDAFC0 = nullptr;
        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(g_0000000141EDAF5C);
        sub_00000001400A1070(8, 0);
    }
    return true;
}
