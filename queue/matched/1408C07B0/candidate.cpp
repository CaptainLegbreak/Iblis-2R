typedef unsigned long long size_t;
struct SlotTag_1408C07B0 {};
inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_1408C07B0) noexcept { return pWhere; }

struct Slot_1408C07B0
{
    void* pData;
    int nCount;

    Slot_1408C07B0() : pData(0), nCount(0) {}
};

struct Object_1408C07B0
{
    int n00;
    void* p08;
    int n10;
    void* p18;
    int n20;
    char pad24[0x0C];
    int n30;
    char pad34[0x0C];
    void* a40[8];
    char pad80[4];
    int n84;
    void* p88;
    void* p90;
    char pad98[8];
    void* pA0;
    int nA8;
    void* pB0;
    int nB8;
    void* pC0;
    int nC8;
    char padCC[0x0C];
    void* pD8;
    void* pE0;
    void* pE8;
    unsigned char bF0;
    unsigned char aSlotBuf[2 * sizeof(Slot_1408C07B0) + 7];
    void* p118;
    void* p120;
    void* p128;

    Object_1408C07B0();
};

// 0x1408C07B0
Object_1408C07B0::Object_1408C07B0()
{
    n00 = 0;
    p08 = 0;
    n10 = 0;
    p18 = 0;
    n20 = 0;
    n30 = 0;
    for (int i = 0; i < 8; ++i)
        a40[i] = 0;
    n84 = 0;
    p88 = 0;
    p90 = 0;
    pA0 = 0;
    nA8 = 0;
    pB0 = 0;
    nB8 = 0;
    pC0 = 0;
    nC8 = 0;
    pD8 = 0;
    pE0 = 0;
    pE8 = 0;
    bF0 = 0;
    Slot_1408C07B0* pSlot = (Slot_1408C07B0*)(((size_t)aSlotBuf + 7) & ~(size_t)7);
    for (int i = 0; i < 2; ++i)
        new (pSlot + i, SlotTag_1408C07B0()) Slot_1408C07B0();
    p118 = 0;
    p120 = 0;
    p128 = 0;
}
