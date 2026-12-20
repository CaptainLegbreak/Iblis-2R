typedef unsigned long long size_t;
struct SlotTag_140932020 {};
inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_140932020) noexcept { return pWhere; }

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

    Object_140932020();   // 0x0000000140932020
};

// 0x140932020
struct Inner_14092A8B0
{
    unsigned char aData[0x218 - 0x180];

    Inner_14092A8B0();   // 0x000000014092A390
};

struct Outer_14092A8B0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    int n10;                            // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    bool b30;                           // 0x30
    char pad31[7];
    bool b38;                           // 0x38
    Object_140932020 tObject;           // 0x40
    char pad170[0x180 - 0x170];
    Inner_14092A8B0 tInner;             // 0x180
    void* p218;                         // 0x218
    void* p220;                         // 0x220
    bool b228;                          // 0x228
    void* p230;                         // 0x230
    void* p238;                         // 0x238
    void* p240;                         // 0x240
    int n248;                           // 0x248
    void* p250;                         // 0x250
    void* p258;                         // 0x258
    void* p260;                         // 0x260
    void* p268;                         // 0x268
    bool b270;                          // 0x270
    char pad271[7];
    bool b278;                          // 0x278
    void* p280;                         // 0x280

    Outer_14092A8B0();
};

// 0x000000014092A8B0
Outer_14092A8B0::Outer_14092A8B0()
    : p00(nullptr), p08(nullptr), n10(-1), p20(nullptr), n28(0), n2C(-1), b30(false), b38(false),
      p218(nullptr), p220(nullptr), b228(false), p230(nullptr), p238(nullptr), p240(nullptr), n248(0),
      p250(nullptr), p258(nullptr), p260(nullptr), p268(nullptr), b270(true), b278(false), p280(nullptr)
{
}
