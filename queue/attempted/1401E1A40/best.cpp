#include <cstring>
#include <new>

extern const char g_0000000141636580[];   // 0x0000000141636580

struct Object_1405F75A0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    void* pOwner;                           // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    float f80;                              // 0x80

    Object_1405F75A0(const char* szName, void* pOwner);   // 0x00000001405F75A0
};

struct InlineString_1401E1A40
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    __forceinline void Set(char* p, unsigned long long n, unsigned long long c) { pData = p; nSize = n; nCapacity = c; pData[n] = 0; }
    __forceinline InlineString_1401E1A40() { Set(aInline, 0, 0x800000000000000Full); }
};
struct Block_1401E1A40
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int a08[8];                             // 0x08

    __forceinline Block_1401E1A40() /**/{ memset(a08, 0, sizeof(a08)); n00 = n04 = 0; }
};
struct BlockB_1401E1A40
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int a08[8];                             // 0x08

    __forceinline BlockB_1401E1A40() /**/: a08() { n00 = 0; n04 = 0; }
};
struct Mid_1401E1A40 : Object_1405F75A0
{
    __forceinline Mid_1401E1A40(const char* szName, void* pOwner) : Object_1405F75A0(szName, pOwner) { pVtbl = g_0000000141636580; }
};
struct Object_1401E1A40 : Mid_1401E1A40
{
    InlineString_1401E1A40 sText;           // 0x88
    int nB0;                                // 0xB0
    int nB4;                                // 0xB4
    int xnSize;                             // 0xB8
    int xnColor1;                           // 0xBC
    int xnColor2;                           // 0xC0
    int xnColor3;                           // 0xC4
    int xnColor4;                           // 0xC8
    int xnColor5;                           // 0xCC
    int xnColor6;                           // 0xD0
    int xnColor7;                           // 0xD4
    int xnColor8;                           // 0xD8
    int xn24;                               // 0xDC
    int xn28;                               // 0xE0
    float xfScaleX;                         // 0xE4
    float xfScaleY;                         // 0xE8
    int xn34;                               // 0xEC
    int xn38;                               // 0xF0
    int xn3C;                               // 0xF4
    bool xb40;                              // 0xF8
    bool xb41;                              // 0xF9
    bool xb42;                              // 0xFA
    int xn44;                               // 0xFC
    bool xb48;                              // 0x100
    Block_1401E1A40 xt4C;                  // 0x104
    int xn74;                               // 0x12C
    int xn78;                               // 0x130
    int xn7C;                               // 0x134
    int xn80;                               // 0x138
    int xn84;                               // 0x13C
    int xn88;                               // 0x140
    int xn8C;                               // 0x144
    int xn90;                               // 0x148
    int xn94;                               // 0x14C
    int xn98;                               // 0x150
    int xn9C;                               // 0x154
    int ynSize;                             // 0x158
    int ynColor1;                           // 0x15C
    int ynColor2;                           // 0x160
    int ynColor3;                           // 0x164
    int ynColor4;                           // 0x168
    int ynColor5;                           // 0x16C
    int ynColor6;                           // 0x170
    int ynColor7;                           // 0x174
    int ynColor8;                           // 0x178
    int yn24;                               // 0x17C
    int yn28;                               // 0x180
    float yfScaleX;                         // 0x184
    float yfScaleY;                         // 0x188
    int yn34;                               // 0x18C
    int yn38;                               // 0x190
    int yn3C;                               // 0x194
    bool yb40;                              // 0x198
    bool yb41;                              // 0x199
    bool yb42;                              // 0x19A
    int yn44;                               // 0x19C
    bool yb48;                              // 0x1A0
    BlockB_1401E1A40 yt4C;                  // 0x1A4
    int yn74;                               // 0x1CC
    int yn78;                               // 0x1D0
    int yn7C;                               // 0x1D4
    int yn80;                               // 0x1D8
    int yn84;                               // 0x1DC
    int yn88;                               // 0x1E0
    int yn8C;                               // 0x1E4
    int yn90;                               // 0x1E8
    int yn94;                               // 0x1EC
    int yn98;                               // 0x1F0
    bool b1F4;                              // 0x1F4
    bool b1F5;                              // 0x1F5
    bool b1F6;                              // 0x1F6
    bool b1F7;                              // 0x1F7
    bool b1F8;                              // 0x1F8
    InlineString_1401E1A40 sFont;           // 0x200
    int n228;                               // 0x228
    int n22C;                               // 0x22C

    Object_1401E1A40(const char* szName, void* pOwner);   // 0x00000001401E1A40

};

// Constructor: the base widget, then its own vtable, two text strings and two default styles.
// 0x00000001401E1A40
Object_1401E1A40::Object_1401E1A40(const char* szName, void* pOwner) : Mid_1401E1A40(szName, pOwner), nB0(14), nB4(0), xnSize(12), xnColor1(0xFF), xnColor2(0xFF), xnColor3(0xFF), xnColor4(0xFF), xnColor5(0xFF), xnColor6(0xFF), xnColor7(0xFF), xnColor8(0xFF), xn24(0), xn28(0), xfScaleX(1.0f), xfScaleY(1.0f), xn34(0), xn38(0), xn3C(-1), xb40(false), xb41(true), xb42(false), xn44(0), xb48(false), xt4C(), xn74(0), xn78(0), xn7C(0), xn80(200), xn84(0), xn88(0), xn8C(0), xn90(255), xn94(0), xn98(0), xn9C(0), ynSize(12), ynColor1(0xFF), ynColor2(0xFF), ynColor3(0xFF), ynColor4(0xFF), ynColor5(0xFF), ynColor6(0xFF), ynColor7(0xFF), ynColor8(0xFF), yn24(0), yn28(0), yfScaleX(1.0f), yfScaleY(1.0f), yn34(0), yn38(0), yn3C(-1), yb40(false), yb41(true), yb42(false), yn44(0), yb48(false), yt4C(), yn74(0), yn78(0), yn7C(0), yn80(200), yn84(0), yn88(0), yn8C(0), yn90(255), yn94(0), yn98(0), b1F4(), b1F5(), b1F6(), b1F7(), b1F8(false), sFont(), n228(0), n22C(0) 
{
}
