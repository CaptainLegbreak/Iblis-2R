#include <cstring>
#include <new>

extern const char g_00000001417227D0[];   // 0x00000001417227D0

struct Object_140666EE0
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
};
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0

struct InlineString_1402256E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    __forceinline InlineString_1402256E0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }

};

struct Style_1402256E0
{
    int nSize;                              // 0x00
    int aColor[7];                          // 0x04
    int nAlpha;                             // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    float fScaleX;                          // 0x2C
    float fScaleY;                          // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    bool b40;                               // 0x40
    bool b41;                               // 0x41
    bool b42;                               // 0x42
    int n44;                                // 0x44
    bool b48;                               // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int a54[8];                             // 0x54
    int n74;                                // 0x74
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    long long n90;                          // 0x90
    long long n98;                          // 0x98

    __forceinline Style_1402256E0()
    {
        nSize = 0xC;
        for (int i = 0; i < 7; ++i)
            aColor[i] = 0xFF;
        nAlpha = 0xFF;
        n24 = 0;
        n28 = 0;
        fScaleX = 1.0f;
        fScaleY = 1.0f;
        n34 = 0;
        n38 = 0;
        n3C = -1;
        b40 = false;
        b41 = true;
        b42 = false;
        n44 = 0;
        b48 = false;
        memset(a54, 0, sizeof(a54));
        n4C = 0;
        n50 = 0;
        n74 = 0;
        n78 = 0;
        n7C = 0;
        n80 = 200;
        n88 = 0;
        n90 = 0xFF;
        n98 = 0;
    }
};

struct Members_1402256E0
{
    InlineString_1402256E0 sText;           // 0x88
    long long nB0;                          // 0xB0
    Style_1402256E0 tStyle;                 // 0xB8
    Style_1402256E0 tHoverStyle;            // 0x158
    bool b1F8;                              // 0x1F8
    InlineString_1402256E0 sFont;           // 0x200
    void* p228;                             // 0x228

    __forceinline Members_1402256E0() : nB0(0xE), b1F8(false), p228(0) {}
};
struct Object_1402256E0 : Object_140666EE0
{
    Members_1402256E0 tMembers;             // 0x88
};

// Constructor: the base widget, then its own vtable, two text strings and two default styles.
// 0x00000001402256E0
Object_1402256E0* sub_00000001402256E0(Object_1402256E0* pThis, const char* szName, void* pOwner)
{
    sub_0000000140666EE0(pThis, szName, pOwner);
    pThis->pVtbl = g_00000001417227D0;
    new (&pThis->tMembers) Members_1402256E0;
    return pThis;
}
