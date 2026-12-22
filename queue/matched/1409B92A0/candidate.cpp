

// A buffer with its size and capacity.
struct Buffer_140EDB9A0
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    int nUnk10;                         // 0x10
    int nCapacity;                      // 0x14

    Buffer_140EDB9A0() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Shared_140EDB9A0;

#pragma pack(push, 4)
// The loader state (its destructor is 0x140EDBA60).
struct Loader_140EDB9A0
{
    Buffer_140EDB9A0 tBuffer00;         // 0x00
    Buffer_140EDB9A0 tBuffer18;         // 0x18
    Buffer_140EDB9A0 tBuffer30;         // 0x30
    void* p48;                          // 0x48
    unsigned long long n50;             // 0x50
    int n58;                            // 0x58
    unsigned long long n5C;             // 0x5C
    char unk0x64[4];
    Shared_140EDB9A0* pShared68;        // 0x68
    unsigned long long n70;             // 0x70
    unsigned long long n78;             // 0x78
    void* p80;                          // 0x80
    unsigned long long n88;             // 0x88
    void* p90;                          // 0x90
    unsigned long long n98;             // 0x98
    void* pA0;                          // 0xA0
    unsigned long long nA8;             // 0xA8
    void* pB0;                          // 0xB0
    unsigned long long nB8;             // 0xB8
    Shared_140EDB9A0* pSharedC0;        // 0xC0
    void* hEvent;                       // 0xC8
    volatile long nReady;               // 0xD0

    Loader_140EDB9A0();   // 0x0000000140EDB9A0
};
#pragma pack(pop)


extern const char g_0000000141761518[];   // 0x0000000141761518

struct Base_1409B92A0
{
    const void* pVtbl;                      // 0x000
    int n08;                                // 0x008
    void* p10;                              // 0x010
    void* p18;                              // 0x018
    void* p20;                              // 0x020
    char unk0x28[8];

    Base_1409B92A0() : n08(0), p10(nullptr), p18(nullptr), p20(nullptr) {}
};

// non-original split: the base constructor runs first, then the derived vtable goes in before the members
struct VtableSet_1409B92A0 : Base_1409B92A0
{
    VtableSet_1409B92A0() { pVtbl = g_0000000141761518; }
};

struct Owner_1409B92A0 : VtableSet_1409B92A0
{
    void* p30;                              // 0x030
    void* p38;                              // 0x038
    void* p40;                              // 0x040
    void* p48;                              // 0x048
    void* p50;                              // 0x050
    void* p58;                              // 0x058
    void* p60;                              // 0x060
    int n68;                                // 0x068
    char unk0x6C[4];
    Loader_140EDB9A0 tLoader;               // 0x070
    void* p148;                             // 0x148
    void* p150;                             // 0x150
    void* p158;                             // 0x158
    void* p160;                             // 0x160
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8
    void* p1D0;                             // 0x1D0
    void* p1D8;                             // 0x1D8
    void* p1E0;                             // 0x1E0
    void* p1E8;                             // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    void* p208;                             // 0x208
    void* p210;                             // 0x210
    void* p218;                             // 0x218
    void* p220;                             // 0x220
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* p238;                             // 0x238
    void* p240;                             // 0x240
    void* p248;                             // 0x248
    void* p250;                             // 0x250
    void* p258;                             // 0x258
    void* p260;                             // 0x260
    void* p268;                             // 0x268
    void* p270;                             // 0x270
    void* p278;                             // 0x278
    void* p280;                             // 0x280
    void* p288;                             // 0x288
    void* p290;                             // 0x290
    void* p298;                             // 0x298
    void* p2A0;                             // 0x2A0
    void* p2A8;                             // 0x2A8
    void* p2B0;                             // 0x2B0
    void* p2B8;                             // 0x2B8
    void* p2C0;                             // 0x2C0

    Owner_1409B92A0();
};

// Constructor: clears the fields, builds the loader, then clears the slots after it.
// 0x00000001409B92A0
Owner_1409B92A0::Owner_1409B92A0()
    : p30(nullptr), p38(nullptr), p40(nullptr), p48(nullptr),
      p50(nullptr), p58(nullptr), p60(nullptr), n68(0), p148(nullptr), p150(nullptr), p158(nullptr), p160(nullptr), p168(nullptr), p170(nullptr), p178(nullptr), p180(nullptr), p188(nullptr), p190(nullptr), p198(nullptr), p1A0(nullptr), p1A8(nullptr), p1B0(nullptr), p1B8(nullptr), p1C0(nullptr), p1C8(nullptr), p1D0(nullptr), p1D8(nullptr), p1E0(nullptr), p1E8(nullptr), p1F0(nullptr), p1F8(nullptr), p200(nullptr), p208(nullptr), p210(nullptr), p218(nullptr), p220(nullptr), p228(nullptr), p230(nullptr), p238(nullptr), p240(nullptr), p248(nullptr), p250(nullptr), p258(nullptr), p260(nullptr), p268(nullptr), p270(nullptr), p278(nullptr), p280(nullptr), p288(nullptr), p290(nullptr), p298(nullptr), p2A0(nullptr), p2A8(nullptr), p2B0(nullptr), p2B8(nullptr), p2C0(nullptr)
{
}
