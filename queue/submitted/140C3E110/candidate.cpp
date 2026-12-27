#include <new>
#include <string.h>

struct Allocator_140C3E110
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416338B0[];   // 0x00000001416338B0
extern const char g_00000001416A7C10[];   // 0x00000001416A7C10
void* sub_0000000140603A00(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140603A00
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
struct Owner_1401AFA50
{
    Owner_1401AFA50(void* pFirst, void* pSecond);   // 0x00000001401AFA50
};


// The style a text is drawn with: colors, scale, alignment, margins and shadow. A new style starts from the plain
// defaults and then takes the values of the game's default style.
struct TextColor_14008A2A0
{
    int nRed;                               // 0x00
    int nGreen;                             // 0x04
    int nBlue;                              // 0x08
    int nAlpha;                             // 0x0C

    TextColor_14008A2A0() : nRed(0), nGreen(0), nBlue(0), nAlpha(0) {}
    TextColor_14008A2A0(int r, int g, int b, int a) : nRed(r), nGreen(g), nBlue(b), nAlpha(a) {}
};

struct TextPoint_14008A2A0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    TextPoint_14008A2A0() : nX(0), nY(0) {}
};

struct TextScale_14008A2A0
{
    float flX = 1.0f;                       // 0x00
    float flY = 1.0f;                       // 0x04
};

struct TextLayout_14008A2A0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    bool b0C;                               // 0x0C
    bool b0D;                               // 0x0D
    bool b0E;                               // 0x0E
    int n10;                                // 0x10
    bool b14;                               // 0x14

    TextLayout_14008A2A0() : n00(0), n04(0), n08(-1), b0C(false), b0D(true), b0E(false), n10(0), b14(false) {}
};

struct TextShadow_14008A2A0
{
    int n00;                                // 0x00
    TextColor_14008A2A0 tFirst;             // 0x04
    TextColor_14008A2A0 tSecond;            // 0x14
    int n24;                                // 0x24

    TextShadow_14008A2A0() : n00(0), tFirst(0, 0, 200, 0), tSecond(0, 0, 255, 0), n24(0) {}
};

struct TextBlock_14008A2A0
{
    int nData[4];
};

struct TextFace_14008A2A0
{
    int n00;                                // 0x00
    int nSize;                              // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    TextPoint_14008A2A0 tOffset;            // 0x28
    TextScale_14008A2A0 tScale;             // 0x30
    TextLayout_14008A2A0 tLayout;           // 0x38
    int n50;                                // 0x50
    int n54;                                // 0x54
    TextBlock_14008A2A0 t58[2];             // 0x58

    TextFace_14008A2A0()
    {
        n00 = 0;
        nSize = 12;
        n08 = 255;
        n0C = 255;
        n10 = 255;
        n14 = 255;
        n18 = 255;
        n1C = 255;
        n20 = 255;
        n24 = 255;
        tOffset.nX = 0;
        memset(t58, 0, sizeof(t58));
        n50 = 0;
        n54 = 0;
    }
};

struct TextFont_14008A2A0 : TextFace_14008A2A0
{
    TextShadow_14008A2A0 tShadow;           // 0x78
};

struct __declspec(align(16)) Style_14008A2A0
{
    TextFont_14008A2A0 tFont;               // 0x000
    int nA0 = 0;                            // 0x0A0
    int nA4 = 1;                            // 0x0A4
    int nA8 = 2;                            // 0x0A8
    int nAC = 8;                            // 0x0AC
    TextColor_14008A2A0 tB0;                // 0x0B0
    TextColor_14008A2A0 tC0;                // 0x0C0
    bool bD0;                               // 0x0D0
    bool bD1;                               // 0x0D1
    int nD4;                                // 0x0D4
    TextBlock_14008A2A0 tD8;                // 0x0D8
    TextBlock_14008A2A0 tE8;                // 0x0E8
    TextBlock_14008A2A0 tF8;                // 0x0F8
    TextBlock_14008A2A0 t108;               // 0x108
    TextBlock_14008A2A0 t118;               // 0x118
    TextBlock_14008A2A0 t128;               // 0x128
    bool b138 = true;                       // 0x138
    int n13C[2] = {};                       // 0x13C
    bool b144;                              // 0x144

    Style_14008A2A0();
};

extern Style_14008A2A0 g_00000001419991D0;   // 0x00000001419991D0
// iblis: differs the default style is the whole object that this constructor fills
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline bool IsHandheld()
{
    return false;
}

inline bool IsGamepadMode()
{
    return IsHandheld() || g_0000000141DCF25F != 0;
}

inline Style_14008A2A0::Style_14008A2A0()
{
    tFont = g_00000001419991D0.tFont;
    tB0 = g_00000001419991D0.tB0;
    tC0 = g_00000001419991D0.tC0;
    bD0 = g_00000001419991D0.bD0;
    bD1 = g_00000001419991D0.bD1;
    nD4 = g_00000001419991D0.nD4;
    tD8 = g_00000001419991D0.tD8;
    tE8 = g_00000001419991D0.tE8;
    tF8 = g_00000001419991D0.tF8;
    t108 = g_00000001419991D0.t108;
    t118 = g_00000001419991D0.t118;
    const TextBlock_14008A2A0 tLast = g_00000001419991D0.t128;
    b144 = IsGamepadMode();
    t128 = tLast;
}

// Copied in: the default style's constructor, so that the compiler knows which registers it leaves alone.
// 0x000000014008A2A0
static __declspec(noinline) Style_14008A2A0* sub_000000014008A2A0(Style_14008A2A0* pThis)
{
    return new (pThis) Style_14008A2A0();
}

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140C3E110
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    void InitImage()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct ImageWidget_140C3E110
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x108 - 0x8];
    String_140C3E110 t108;                  // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
};

struct SkillIcon_140C3E110
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x558 - 0x8];
    ImageWidget_140C3E110 tImage;           // 0x558
    String_140C3E110 t698;                  // 0x698
    char aStyle[0x258];                     // 0x6C0
    float fl918;                            // 0x918
    float fl91C;                            // 0x91C
    float fl920;                            // 0x920
    float fl924;                            // 0x924
    float fl928;                            // 0x928
    float fl92C;                            // 0x92C
    float fl930;                            // 0x930
    float fl934;                            // 0x934
    String_140C3E110 t938;                  // 0x938
    int n960;                               // 0x960
    int n964;                               // 0x964
    int n968;                               // 0x968
    int n96C;                               // 0x96C
};
#pragma pack(pop)

inline void ConstructImage(ImageWidget_140C3E110* pThis, const char* szName, void* pOwner)
{
    ((void*)new (pThis) Owner_1401AFA50((void*)szName, pOwner));
    pThis->pVtbl = g_00000001416338B0;
    pThis->t108.InitImage();
    pThis->p130 = 0;
    pThis->p138 = 0;
}

inline SkillIcon_140C3E110* Construct_140C3E110(SkillIcon_140C3E110* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140603A00(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416A7C10;
    ConstructImage(&pThis->tImage, "SkillIconImage", pThis);
    pThis->t698.Init();
    sub_000000014008A2A0(reinterpret_cast<Style_14008A2A0*>(pThis->aStyle));
    pThis->fl918 = 1.0f;
    pThis->fl91C = 1.0f;
    pThis->fl920 = 1.0f;
    pThis->fl924 = 1.0f;
    pThis->fl928 = 1.0f;
    pThis->fl92C = 0.3f;
    pThis->fl930 = 0.3f;
    pThis->fl934 = 1.0f;
    pThis->t938.Init();
    pThis->n960 = -1;
    pThis->n964 = 0;
    pThis->n968 = 0;
    pThis->n96C = 0;
    return pThis;
}

// Allocates the 0x970-byte skill icon from the shared allocator, runs the base constructor with the two arguments, then
// builds its image child, its two strings and its text style. Null when the allocation fails.
// 0x0000000140C3E110
SkillIcon_140C3E110* sub_0000000140C3E110(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C3E110*>((char*)&g_0000000141998D18)->Alloc(0x970, 4);
    return pMemory ? Construct_140C3E110((SkillIcon_140C3E110*)pMemory, pFirst, pSecond) : 0;
}
