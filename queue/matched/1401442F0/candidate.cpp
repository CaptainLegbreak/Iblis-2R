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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD50;   // 0x0000000141DEBD50
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_0000000140147D10();   // 0x0000000140147D10

// 0x00000001401442F0
bool sub_00000001401442F0(void* pUnused)
{
    if (g_0000000141DEBC30)
        return false;
    if (g_0000000141DEBD50)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        sub_00000001400F0180(1, nullptr, nullptr, nullptr, false);
        g_0000000141DEBD50 = nullptr;
        sub_0000000140147D10();
    }
    return true;
}
