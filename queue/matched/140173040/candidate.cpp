// Unless busy, releases the pending buffer when the handle is set: frees it, resets the context value, plays sound 1,
// clears the handle and refreshes. Returns false when busy.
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
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_00000001401768B0();   // 0x00000001401768B0

// 0x0000000140173040
bool sub_0000000140173040(void* pUnused)
{
    if (g_0000000141EDAEA0)
        return false;
    if (g_0000000141EDAFB8)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        sub_000000014010F530(1, nullptr, nullptr, nullptr, false);
        g_0000000141EDAFB8 = nullptr;
        sub_00000001401768B0();
    }
    return true;
}
