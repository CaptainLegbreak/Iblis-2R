#include <new>
// The FocusableWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014173F050[];   // 0x000000014173F050

struct FocusableWidget_0000000140672D80 : EnumType_000000014014D5A0
{
    FocusableWidget_0000000140672D80(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014173F050;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B6E50, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B6E50();   // 0x00000001415B6E50

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2DE40[];   // 0x0000000141D2DE40
extern void* g_000000014205FF20;   // 0x000000014205FF20
extern int g_000000014205FF18;   // 0x000000014205FF18
extern int g_000000014205FF1C;   // 0x000000014205FF1C

// 0x0000000140672D80
EnumType_000000014014D5A0* sub_0000000140672D80()
{
    if (g_000000014205FF18 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FF18);
        if (g_000000014205FF18 == -1)
        {
            g_0000000141D2DE40[0].nKind = 3;
            g_0000000141D2DE40[0].nOffset = 0x88;
            g_0000000141D2DE40[0].pType = nullptr;
            g_0000000141D2DE40[0].tSize.nSize = 0x28;
            g_0000000141D2DE40[0].tSize.nCountSize = -1;
            g_0000000141D2DE40[0].tSize.nCountOffset = -1;
            g_0000000141D2DE40[1].szName = "tooltipStyle";
            g_0000000141D2DE40[1].nKind = 4;
            g_0000000141D2DE40[1].nOffset = 0xB0;
            g_0000000141D2DE40[1].pType = (const void*)sub_0000000140665A70("TooltipStyle");
            g_0000000141D2DE40[1].tSize.nSize = 0x258;
            g_0000000141D2DE40[1].tSize.nCountSize = -1;
            g_0000000141D2DE40[1].tSize.nCountOffset = -1;
            g_0000000141D2DE40[2].szName = "buttonLegendAction";
            g_0000000141D2DE40[2].nKind = 5;
            g_0000000141D2DE40[2].nOffset = 0x308;
            g_0000000141D2DE40[2].pType = (const void*)sub_0000000140665A70("ControllerAction");
            g_0000000141D2DE40[2].tSize.nSize = 4;
            g_0000000141D2DE40[2].tSize.nCountSize = -1;
            g_0000000141D2DE40[2].tSize.nCountOffset = -1;
            g_0000000141D2DE40[3].szName = "buttonLegendString";
            g_0000000141D2DE40[3].nKind = 3;
            g_0000000141D2DE40[3].nOffset = 0x310;
            g_0000000141D2DE40[3].pType = nullptr;
            g_0000000141D2DE40[3].tSize.nSize = 0x28;
            g_0000000141D2DE40[3].tSize.nCountSize = -1;
            g_0000000141D2DE40[3].tSize.nCountOffset = -1;
            g_0000000141D2DE40[4].szName = "navigation";
            g_0000000141D2DE40[4].nKind = 4;
            g_0000000141D2DE40[4].nOffset = 0x338;
            g_0000000141D2DE40[4].pType = (const void*)sub_0000000140665A70("FocusNavigation");
            g_0000000141D2DE40[4].tSize.nSize = 0x120;
            g_0000000141D2DE40[4].tSize.nCountSize = -1;
            g_0000000141D2DE40[4].tSize.nCountOffset = -1;
            g_0000000141D2DE40[5].szName = "focusOnMouseOver";
            g_0000000141D2DE40[5].nKind = 1;
            g_0000000141D2DE40[5].nOffset = 0x458;
            g_0000000141D2DE40[5].pType = nullptr;
            g_0000000141D2DE40[5].tSize.nSize = 1;
            g_0000000141D2DE40[5].tSize.nCountSize = -1;
            g_0000000141D2DE40[5].tSize.nCountOffset = -1;
            g_0000000141D2DE40[6].szName = "focusIndicatorVisible";
            g_0000000141D2DE40[6].nKind = 1;
            g_0000000141D2DE40[6].nOffset = 0x459;
            g_0000000141D2DE40[6].pType = nullptr;
            g_0000000141D2DE40[6].tSize.nSize = 1;
            g_0000000141D2DE40[6].tSize.nCountSize = -1;
            g_0000000141D2DE40[6].tSize.nCountOffset = -1;
            g_0000000141D2DE40[7].szName = "focusIndicatorFilename";
            g_0000000141D2DE40[7].nKind = 3;
            g_0000000141D2DE40[7].nOffset = 0x488;
            g_0000000141D2DE40[7].pType = nullptr;
            g_0000000141D2DE40[7].tSize.nSize = 0x28;
            g_0000000141D2DE40[7].tSize.nCountSize = 4;
            g_0000000141D2DE40[7].tSize.nCountOffset = 0x528;
            g_0000000141D2DE40[8].szName = "focusIndicatorOffset";
            g_0000000141D2DE40[8].nKind = 4;
            g_0000000141D2DE40[8].nOffset = 0x52C;
            g_0000000141D2DE40[8].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2DE40[8].tSize.nSize = 8;
            g_0000000141D2DE40[8].tSize.nCountSize = -1;
            g_0000000141D2DE40[8].tSize.nCountOffset = -1;
            g_0000000141D2DE40[9].szName = "focusIndicatorPadding";
            g_0000000141D2DE40[9].nKind = 4;
            g_0000000141D2DE40[9].nOffset = 0x534;
            g_0000000141D2DE40[9].pType = (const void*)sub_0000000140665A70("IntRectMargin");
            g_0000000141D2DE40[9].tSize.nSize = 0x10;
            g_0000000141D2DE40[9].tSize.nCountSize = -1;
            g_0000000141D2DE40[9].tSize.nCountOffset = -1;
            g_0000000141D2DE40[10].szName = "useParentRectAsFocusRect";
            g_0000000141D2DE40[10].nKind = 1;
            g_0000000141D2DE40[10].nOffset = 0x45A;
            g_0000000141D2DE40[10].pType = nullptr;
            g_0000000141D2DE40[10].tSize.nSize = 1;
            g_0000000141D2DE40[10].tSize.nCountSize = -1;
            g_0000000141D2DE40[10].tSize.nCountOffset = -1;
            new (&g_0000000141D2DE40[11]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014205FF18);
        }
    }
    if (g_000000014205FF1C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FF1C);
        if (g_000000014205FF1C == -1)
        {
            new (&g_000000014205FF20) FocusableWidget_0000000140672D80("FocusableWidget", (long long)sub_0000000140665A70("Widget"), g_0000000141D2DE40);
            atexit(sub_00000001415B6E50);
            crt::_Init_thread_footer(&g_000000014205FF1C);
        }
    }
    return (EnumType_000000014014D5A0*)&g_000000014205FF20;
}

