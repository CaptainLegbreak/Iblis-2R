#include <new>
// The SkillsTreePanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141797080[];   // 0x0000000141797080

struct SkillsTreePanel_0000000140CCBDC0 : EnumType_000000014014D5A0
{
    SkillsTreePanel_0000000140CCBDC0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141797080;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401F0850
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401F0850
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401F0850 tSize;           // 0x20
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guards of two function-local statics, the table and the type, spelled out as the compiler writes them.
// The plain statics were tried and aren't equal: the compiler puts the table's leading constant rows in the image data, where
// the original stores them on the first call. With a helper that keeps those stores the bytes are still off, because the
// stores are scheduled in groups that start two instructions later than the original's. The footer stands in a namespace here,
// because under both plain names the compiler takes the block behind a guard for one that hardly ever runs and moves it to
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415D5560, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415D5560();   // 0x00000001415D5560

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D347F0[];   // 0x0000000141D347F0
extern void* g_000000014261AAF8;   // 0x000000014261AAF8
extern int g_000000014261ABE0;   // 0x000000014261ABE0
extern int g_000000014261ABD8;   // 0x000000014261ABD8

// 0x0000000140CCBDC0
EnumType_000000014014D5A0* sub_0000000140CCBDC0()
{
    if (g_000000014261ABE0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014261ABE0);
        if (g_000000014261ABE0 == -1)
        {
            g_0000000141D347F0[0].nKind = 0;
            g_0000000141D347F0[0].nOffset = 0x168;
            g_0000000141D347F0[0].pType = nullptr;
            g_0000000141D347F0[0].tSize.nSize = 4;
            g_0000000141D347F0[0].tSize.nCountSize = 6;
            g_0000000141D347F0[0].tSize.nCountOffset = -1;
            g_0000000141D347F0[1].szName = "skillColumn";
            g_0000000141D347F0[1].nKind = 0;
            g_0000000141D347F0[1].nOffset = 0x180;
            g_0000000141D347F0[1].pType = nullptr;
            g_0000000141D347F0[1].tSize.nSize = 4;
            g_0000000141D347F0[1].tSize.nCountSize = 3;
            g_0000000141D347F0[1].tSize.nCountOffset = -1;
            g_0000000141D347F0[2].szName = "skillButtonFile";
            g_0000000141D347F0[2].nKind = 3;
            g_0000000141D347F0[2].nOffset = 0x190;
            g_0000000141D347F0[2].pType = nullptr;
            g_0000000141D347F0[2].tSize.nSize = 0x28;
            g_0000000141D347F0[2].tSize.nCountSize = 8;
            g_0000000141D347F0[2].tSize.nCountOffset = -1;
            g_0000000141D347F0[3].szName = "skillBackgroundFile";
            g_0000000141D347F0[3].nKind = 3;
            g_0000000141D347F0[3].nOffset = 0x2D0;
            g_0000000141D347F0[3].pType = nullptr;
            g_0000000141D347F0[3].tSize.nSize = 0x28;
            g_0000000141D347F0[3].tSize.nCountSize = 8;
            g_0000000141D347F0[3].tSize.nCountOffset = -1;
            g_0000000141D347F0[4].szName = "textTab0";
            g_0000000141D347F0[4].nKind = 3;
            g_0000000141D347F0[4].nOffset = 0x410;
            g_0000000141D347F0[4].pType = nullptr;
            g_0000000141D347F0[4].tSize.nSize = 0x28;
            g_0000000141D347F0[4].tSize.nCountSize = 8;
            g_0000000141D347F0[4].tSize.nCountOffset = -1;
            g_0000000141D347F0[5].szName = "textTab1";
            g_0000000141D347F0[5].nKind = 3;
            g_0000000141D347F0[5].nOffset = 0x550;
            g_0000000141D347F0[5].pType = nullptr;
            g_0000000141D347F0[5].tSize.nSize = 0x28;
            g_0000000141D347F0[5].tSize.nCountSize = 8;
            g_0000000141D347F0[5].tSize.nCountOffset = -1;
            g_0000000141D347F0[6].szName = "textTab2";
            g_0000000141D347F0[6].nKind = 3;
            g_0000000141D347F0[6].nOffset = 0x690;
            g_0000000141D347F0[6].pType = nullptr;
            g_0000000141D347F0[6].tSize.nSize = 0x28;
            g_0000000141D347F0[6].tSize.nCountSize = 8;
            g_0000000141D347F0[6].tSize.nCountOffset = -1;
            g_0000000141D347F0[7].szName = "lockedColor";
            g_0000000141D347F0[7].nKind = 4;
            g_0000000141D347F0[7].nOffset = 0x7D0;
            g_0000000141D347F0[7].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[7].tSize.nSize = 0x10;
            g_0000000141D347F0[7].tSize.nCountSize = -1;
            g_0000000141D347F0[7].tSize.nCountOffset = -1;
            g_0000000141D347F0[8].szName = "grantedColor";
            g_0000000141D347F0[8].nKind = 4;
            g_0000000141D347F0[8].nOffset = 0x7E0;
            g_0000000141D347F0[8].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[8].tSize.nSize = 0x10;
            g_0000000141D347F0[8].tSize.nCountSize = -1;
            g_0000000141D347F0[8].tSize.nCountOffset = -1;
            g_0000000141D347F0[9].szName = "disabledButtonTint";
            g_0000000141D347F0[9].nKind = 4;
            g_0000000141D347F0[9].nOffset = 0x7F0;
            g_0000000141D347F0[9].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D347F0[9].tSize.nSize = 0x10;
            g_0000000141D347F0[9].tSize.nCountSize = -1;
            g_0000000141D347F0[9].tSize.nCountOffset = -1;
            g_0000000141D347F0[10].szName = "hoverButtonTint";
            g_0000000141D347F0[10].nKind = 4;
            g_0000000141D347F0[10].nOffset = 0x800;
            g_0000000141D347F0[10].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D347F0[10].tSize.nSize = 0x10;
            g_0000000141D347F0[10].tSize.nCountSize = -1;
            g_0000000141D347F0[10].tSize.nCountOffset = -1;
            g_0000000141D347F0[11].szName = "grantedButtonTint";
            g_0000000141D347F0[11].nKind = 4;
            g_0000000141D347F0[11].nOffset = 0x810;
            g_0000000141D347F0[11].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D347F0[11].tSize.nSize = 0x10;
            g_0000000141D347F0[11].tSize.nCountSize = -1;
            g_0000000141D347F0[11].tSize.nCountOffset = -1;
            g_0000000141D347F0[12].szName = "activeTabFontColor";
            g_0000000141D347F0[12].nKind = 4;
            g_0000000141D347F0[12].nOffset = 0x820;
            g_0000000141D347F0[12].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[12].tSize.nSize = 0x10;
            g_0000000141D347F0[12].tSize.nCountSize = -1;
            g_0000000141D347F0[12].tSize.nCountOffset = -1;
            g_0000000141D347F0[13].szName = "inactiveTabFontColor";
            g_0000000141D347F0[13].nKind = 4;
            g_0000000141D347F0[13].nOffset = 0x830;
            g_0000000141D347F0[13].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[13].tSize.nSize = 0x10;
            g_0000000141D347F0[13].tSize.nCountSize = -1;
            g_0000000141D347F0[13].tSize.nCountOffset = -1;
            g_0000000141D347F0[14].szName = "cancelPositionX";
            g_0000000141D347F0[14].nKind = 0;
            g_0000000141D347F0[14].nOffset = 0x860;
            g_0000000141D347F0[14].pType = nullptr;
            g_0000000141D347F0[14].tSize.nSize = 4;
            g_0000000141D347F0[14].tSize.nCountSize = 3;
            g_0000000141D347F0[14].tSize.nCountOffset = -1;
            g_0000000141D347F0[15].szName = "cancelPositionCode";
            g_0000000141D347F0[15].nKind = 0;
            g_0000000141D347F0[15].nOffset = 0x86C;
            g_0000000141D347F0[15].pType = nullptr;
            g_0000000141D347F0[15].tSize.nSize = 4;
            g_0000000141D347F0[15].tSize.nCountSize = 8;
            g_0000000141D347F0[15].tSize.nCountOffset = -1;
            g_0000000141D347F0[16].szName = "skillButtonPadding";
            g_0000000141D347F0[16].nKind = 4;
            g_0000000141D347F0[16].nOffset = 0x88C;
            g_0000000141D347F0[16].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D347F0[16].tSize.nSize = 8;
            g_0000000141D347F0[16].tSize.nCountSize = -1;
            g_0000000141D347F0[16].tSize.nCountOffset = -1;
            g_0000000141D347F0[17].szName = "focusIndicatorFilename";
            g_0000000141D347F0[17].nKind = 3;
            g_0000000141D347F0[17].nOffset = 0x898;
            g_0000000141D347F0[17].pType = nullptr;
            g_0000000141D347F0[17].tSize.nSize = 0x28;
            g_0000000141D347F0[17].tSize.nCountSize = -1;
            g_0000000141D347F0[17].tSize.nCountOffset = -1;
            g_0000000141D347F0[18].szName = "focusIndicatorOffset";
            g_0000000141D347F0[18].nKind = 4;
            g_0000000141D347F0[18].nOffset = 0x8C0;
            g_0000000141D347F0[18].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D347F0[18].tSize.nSize = 8;
            g_0000000141D347F0[18].tSize.nCountSize = -1;
            g_0000000141D347F0[18].tSize.nCountOffset = -1;
            g_0000000141D347F0[19].szName = "focusIndicatorPadding";
            g_0000000141D347F0[19].nKind = 4;
            g_0000000141D347F0[19].nOffset = 0x8C8;
            g_0000000141D347F0[19].pType = (const void*)sub_0000000140665A70("IntRectMargin");
            g_0000000141D347F0[19].tSize.nSize = 0x10;
            g_0000000141D347F0[19].tSize.nCountSize = -1;
            g_0000000141D347F0[19].tSize.nCountOffset = -1;
            g_0000000141D347F0[20].szName = "skillChoicesRemainingActiveFontColor";
            g_0000000141D347F0[20].nKind = 4;
            g_0000000141D347F0[20].nOffset = 0x840;
            g_0000000141D347F0[20].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[20].tSize.nSize = 0x10;
            g_0000000141D347F0[20].tSize.nCountSize = -1;
            g_0000000141D347F0[20].tSize.nCountOffset = -1;
            g_0000000141D347F0[21].szName = "skillChoicesRemainingInactiveFontColor";
            g_0000000141D347F0[21].nKind = 4;
            g_0000000141D347F0[21].nOffset = 0x850;
            g_0000000141D347F0[21].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D347F0[21].tSize.nSize = 0x10;
            g_0000000141D347F0[21].tSize.nCountSize = -1;
            g_0000000141D347F0[21].tSize.nCountOffset = -1;
            new (&g_0000000141D347F0[22]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014261ABE0);
        }
    }
    if (g_000000014261ABD8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014261ABD8);
        if (g_000000014261ABD8 == -1)
        {
            new (&g_000000014261AAF8) SkillsTreePanel_0000000140CCBDC0("SkillsTreePanel", (long long)sub_0000000140665A70("Panel"), g_0000000141D347F0);
            atexit(sub_00000001415D5560);
            crt::_Init_thread_footer(&g_000000014261ABD8);
        }
    }
    return (EnumType_000000014014D5A0*)&g_000000014261AAF8;
}

