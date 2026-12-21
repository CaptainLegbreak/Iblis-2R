typedef unsigned long long size_t;
struct SlotTag_140932020 {};
inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_140932020) noexcept { return pWhere; }

namespace {
struct Slot_140932020
{
    void* pData;
    int nCount;

    Slot_140932020() : pData(0), nCount(0) {}
};

struct Object_140932020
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
    unsigned char aSlotBuf[2 * sizeof(Slot_140932020) + 7];
    void* p118;
    void* p120;
    void* p128;

    __declspec(noinline) Object_140932020();
};

}
// 0x140932020
Object_140932020::Object_140932020()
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
    Slot_140932020* pSlot = (Slot_140932020*)(((size_t)aSlotBuf + 7) & ~(size_t)7);
    for (int i = 0; i < 2; ++i)
        new (pSlot + i, SlotTag_140932020()) Slot_140932020();
    p118 = 0;
    p120 = 0;
    p128 = 0;
}

struct Outer_14092A7E0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char pad11[0x20 - 0x11];
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    bool b30;                               // 0x30
    char pad31[7];
    bool b38;                               // 0x38
    char pad39[7];
    Object_140932020 tInner;                // 0x40
    char pad170[0x180 - 0x170];
    struct Pair { void* p; int n; Pair() : p(nullptr), n(0) {} }; Pair a180, a190, a1A0, a1B0, a1C0, a1D0, a1E0; // 0x180
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    bool b200;                              // 0x200
    char pad201[7];
    void* p208;                             // 0x208
    int n210;                               // 0x210
    char pad214[4];
    void* p218;                             // 0x218

    Outer_14092A7E0();
};

// Constructor: clears the header fields (+0x2C = -1), constructs the inner object at 0x40, clears the rest.
// Inner object (0x140932020) in an anonymous namespace so the compiler knows its register use, as LTCG did.
// 0x000000014092A7E0
Outer_14092A7E0::Outer_14092A7E0()
    : p00(0), p08(0), b10(false), p20(0), n28(0), n2C(-1), b30(false), b38(false), tInner(),
      p1F0(0), p1F8(0), b200(false), p208(0), n210(0), p218(0)
{
}
