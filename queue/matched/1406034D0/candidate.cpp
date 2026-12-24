#include <new>
// The FocusableWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416523C0[];   // 0x00000001416523C0

struct FocusableWidget_00000001406034D0 : EnumType_0000000140122310
{
    FocusableWidget_00000001406034D0(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416523C0;
    }
};

// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401AE120
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401AE120
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401AE120 tSize;           // 0x20
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guards of two function-local statics, the table and the type, spelled out as the compiler writes them.
// The plain statics were tried and aren't equal: the compiler puts the table's leading constant rows in the image data, where
// the original stores them on the first call. With a helper that keeps those stores the bytes are still off, because the
// stores are scheduled in groups that start two instructions later than the original's. The footer stands in a namespace here,
// because under both plain names the compiler takes the block behind a guard for one that hardly ever runs and moves it to
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415286D0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_00000001415286D0();   // 0x00000001415286D0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3EC20[];   // 0x0000000141C3EC20
extern void* g_0000000141F70B10;   // 0x0000000141F70B10
extern int g_0000000141F70B08;   // 0x0000000141F70B08
extern int g_0000000141F70B0C;   // 0x0000000141F70B0C

// 0x00000001406034D0
EnumType_0000000140122310* sub_00000001406034D0()
{
    if (g_0000000141F70B08 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70B08);
        if (g_0000000141F70B08 == -1)
        {
            g_0000000141C3EC20[0].nKind = 3;
            g_0000000141C3EC20[0].nOffset = 0x88;
            g_0000000141C3EC20[0].pType = nullptr;
            g_0000000141C3EC20[0].tSize.nSize = 0x28;
            g_0000000141C3EC20[0].tSize.nCountSize = -1;
            g_0000000141C3EC20[0].tSize.nCountOffset = -1;
            g_0000000141C3EC20[1].szName = "tooltipStyle";
            g_0000000141C3EC20[1].nKind = 4;
            g_0000000141C3EC20[1].nOffset = 0xB0;
            g_0000000141C3EC20[1].pType = (const void*)sub_00000001405F6130("TooltipStyle");
            g_0000000141C3EC20[1].tSize.nSize = 0x258;
            g_0000000141C3EC20[1].tSize.nCountSize = -1;
            g_0000000141C3EC20[1].tSize.nCountOffset = -1;
            g_0000000141C3EC20[2].szName = "buttonLegendAction";
            g_0000000141C3EC20[2].nKind = 5;
            g_0000000141C3EC20[2].nOffset = 0x308;
            g_0000000141C3EC20[2].pType = (const void*)sub_00000001405F6130("ControllerAction");
            g_0000000141C3EC20[2].tSize.nSize = 4;
            g_0000000141C3EC20[2].tSize.nCountSize = -1;
            g_0000000141C3EC20[2].tSize.nCountOffset = -1;
            g_0000000141C3EC20[3].szName = "buttonLegendString";
            g_0000000141C3EC20[3].nKind = 3;
            g_0000000141C3EC20[3].nOffset = 0x310;
            g_0000000141C3EC20[3].pType = nullptr;
            g_0000000141C3EC20[3].tSize.nSize = 0x28;
            g_0000000141C3EC20[3].tSize.nCountSize = -1;
            g_0000000141C3EC20[3].tSize.nCountOffset = -1;
            g_0000000141C3EC20[4].szName = "navigation";
            g_0000000141C3EC20[4].nKind = 4;
            g_0000000141C3EC20[4].nOffset = 0x338;
            g_0000000141C3EC20[4].pType = (const void*)sub_00000001405F6130("FocusNavigation");
            g_0000000141C3EC20[4].tSize.nSize = 0x120;
            g_0000000141C3EC20[4].tSize.nCountSize = -1;
            g_0000000141C3EC20[4].tSize.nCountOffset = -1;
            g_0000000141C3EC20[5].szName = "focusOnMouseOver";
            g_0000000141C3EC20[5].nKind = 1;
            g_0000000141C3EC20[5].nOffset = 0x458;
            g_0000000141C3EC20[5].pType = nullptr;
            g_0000000141C3EC20[5].tSize.nSize = 1;
            g_0000000141C3EC20[5].tSize.nCountSize = -1;
            g_0000000141C3EC20[5].tSize.nCountOffset = -1;
            g_0000000141C3EC20[6].szName = "focusIndicatorVisible";
            g_0000000141C3EC20[6].nKind = 1;
            g_0000000141C3EC20[6].nOffset = 0x459;
            g_0000000141C3EC20[6].pType = nullptr;
            g_0000000141C3EC20[6].tSize.nSize = 1;
            g_0000000141C3EC20[6].tSize.nCountSize = -1;
            g_0000000141C3EC20[6].tSize.nCountOffset = -1;
            g_0000000141C3EC20[7].szName = "focusIndicatorFilename";
            g_0000000141C3EC20[7].nKind = 3;
            g_0000000141C3EC20[7].nOffset = 0x488;
            g_0000000141C3EC20[7].pType = nullptr;
            g_0000000141C3EC20[7].tSize.nSize = 0x28;
            g_0000000141C3EC20[7].tSize.nCountSize = 4;
            g_0000000141C3EC20[7].tSize.nCountOffset = 0x528;
            g_0000000141C3EC20[8].szName = "focusIndicatorOffset";
            g_0000000141C3EC20[8].nKind = 4;
            g_0000000141C3EC20[8].nOffset = 0x52C;
            g_0000000141C3EC20[8].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3EC20[8].tSize.nSize = 8;
            g_0000000141C3EC20[8].tSize.nCountSize = -1;
            g_0000000141C3EC20[8].tSize.nCountOffset = -1;
            g_0000000141C3EC20[9].szName = "focusIndicatorPadding";
            g_0000000141C3EC20[9].nKind = 4;
            g_0000000141C3EC20[9].nOffset = 0x534;
            g_0000000141C3EC20[9].pType = (const void*)sub_00000001405F6130("IntRectMargin");
            g_0000000141C3EC20[9].tSize.nSize = 0x10;
            g_0000000141C3EC20[9].tSize.nCountSize = -1;
            g_0000000141C3EC20[9].tSize.nCountOffset = -1;
            g_0000000141C3EC20[10].szName = "useParentRectAsFocusRect";
            g_0000000141C3EC20[10].nKind = 1;
            g_0000000141C3EC20[10].nOffset = 0x45A;
            g_0000000141C3EC20[10].pType = nullptr;
            g_0000000141C3EC20[10].tSize.nSize = 1;
            g_0000000141C3EC20[10].tSize.nCountSize = -1;
            g_0000000141C3EC20[10].tSize.nCountOffset = -1;
            new (&g_0000000141C3EC20[11]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F70B08);
        }
    }
    if (g_0000000141F70B0C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70B0C);
        if (g_0000000141F70B0C == -1)
        {
            new (&g_0000000141F70B10) FocusableWidget_00000001406034D0("FocusableWidget", (long long)sub_00000001405F6130("Widget"), g_0000000141C3EC20);
            atexit(sub_00000001415286D0);
            crt::_Init_thread_footer(&g_0000000141F70B0C);
        }
    }
    return (EnumType_0000000140122310*)&g_0000000141F70B10;
}

