// A table of five ordered sets (each an empty tree header: no root, first and last pointing at the header, count 0)
// with bookkeeping between them, all cleared; the owner pointer goes at 0x08.
struct Head_141507460
{
    void* pRoot;
    Head_141507460* pFirst;
    Head_141507460* pLast;
    bool bFlag;
    unsigned long long nCount;

    Head_141507460() : pRoot(nullptr), pFirst(this), pLast(this), bFlag(false), nCount(0) {}
};

extern const char g_000000014181D7D8[];   // 0x000000014181D7D8

struct Sets_141507460
{
    const void* pVtbl;                      // 0x00
    void* pOwner;                           // 0x08
    void* p10;                              // 0x10
    Head_141507460 tHead18;   // 0x18
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50
    void* p58;                      // 0x58
    void* p60;                      // 0x60
    void* p68;                      // 0x68
    void* p70;                      // 0x70
    void* p78;                      // 0x78
    void* p80;                      // 0x80
    void* p88;                      // 0x88
    void* p90;                      // 0x90
    void* p98;                      // 0x98
    void* pA0;                      // 0xA0
    void* pA8;                      // 0xA8
    void* pB0;                      // 0xB0
    void* pB8;                      // 0xB8
    Head_141507460 tHeadC0;   // 0xC0
    void* pE8;                      // 0xE8
    void* pF0;                      // 0xF0
    void* pF8;                      // 0xF8
    void* p100;                     // 0x100
    void* p108;                     // 0x108
    Head_141507460 tHead110;  // 0x110
    void* p138;                     // 0x138
    void* p140;                     // 0x140
    void* p148;                     // 0x148
    void* p150;                     // 0x150
    void* p158;                     // 0x158
    Head_141507460 tHead160;  // 0x160
    void* p188;                     // 0x188
    void* p190;                     // 0x190
    void* p198;                     // 0x198
    void* p1A0;                     // 0x1A0
    void* p1A8;                     // 0x1A8
    Head_141507460 tHead1B0;  // 0x1B0
    void* p1D8;                     // 0x1D8
    void* p1E0;                     // 0x1E0

    Sets_141507460(void* pInOwner);
};

// 0x0000000141507460
Sets_141507460::Sets_141507460(void* pInOwner)
    : pVtbl(g_000000014181D7D8), pOwner(pInOwner), p10(nullptr)
{
    p40 = nullptr;
    p48 = nullptr;
    p50 = nullptr;
    p58 = nullptr;
    p60 = nullptr;
    p68 = nullptr;
    p70 = nullptr;
    p78 = nullptr;
    p80 = nullptr;
    p88 = nullptr;
    p90 = nullptr;
    p98 = nullptr;
    pA0 = nullptr;
    pA8 = nullptr;
    pB0 = nullptr;
    pB8 = nullptr;
    pE8 = nullptr;
    pF0 = nullptr;
    pF8 = nullptr;
    p100 = nullptr;
    p108 = nullptr;
    p138 = nullptr;
    p140 = nullptr;
    p148 = nullptr;
    p150 = nullptr;
    p158 = nullptr;
    p188 = nullptr;
    p190 = nullptr;
    p198 = nullptr;
    p1A0 = nullptr;
    p1A8 = nullptr;
    p1D8 = nullptr;
    p1E0 = nullptr;
}
