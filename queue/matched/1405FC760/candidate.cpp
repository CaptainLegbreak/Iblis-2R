#include <new>
// The ButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141651DA0[];   // 0x0000000141651DA0

struct ButtonWidget_00000001405FC760 : WidgetType
{
    ButtonWidget_00000001405FC760(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141651DA0;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415285A0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_00000001415285A0();   // 0x00000001415285A0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3E4A0[];   // 0x0000000141C3E4A0
extern void* g_0000000141F709C8;   // 0x0000000141F709C8
extern int g_0000000141F709F4;   // 0x0000000141F709F4
extern int g_0000000141F709F0;   // 0x0000000141F709F0

// 0x00000001405FC760
WidgetType* sub_00000001405FC760()
{
    if (g_0000000141F709F4 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F709F4);
        if (g_0000000141F709F4 == -1)
        {
            g_0000000141C3E4A0[0].nKind = 6;
            g_0000000141C3E4A0[0].nOffset = 0x558;
            g_0000000141C3E4A0[0].pType = nullptr;
            g_0000000141C3E4A0[0].tSize.nSize = 0x20;
            g_0000000141C3E4A0[0].tSize.nCountSize = -1;
            g_0000000141C3E4A0[0].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[1].szName = "filename";
            g_0000000141C3E4A0[1].nKind = 3;
            g_0000000141C3E4A0[1].nOffset = 0x6C0;
            g_0000000141C3E4A0[1].pType = nullptr;
            g_0000000141C3E4A0[1].tSize.nSize = 0x28;
            g_0000000141C3E4A0[1].tSize.nCountSize = -1;
            g_0000000141C3E4A0[1].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[2].szName = "normalFrame";
            g_0000000141C3E4A0[2].nKind = 0;
            g_0000000141C3E4A0[2].nOffset = 0x6E8;
            g_0000000141C3E4A0[2].pType = nullptr;
            g_0000000141C3E4A0[2].tSize.nSize = 4;
            g_0000000141C3E4A0[2].tSize.nCountSize = -1;
            g_0000000141C3E4A0[2].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[3].szName = "pressedFrame";
            g_0000000141C3E4A0[3].nKind = 0;
            g_0000000141C3E4A0[3].nOffset = 0x6EC;
            g_0000000141C3E4A0[3].pType = nullptr;
            g_0000000141C3E4A0[3].tSize.nSize = 4;
            g_0000000141C3E4A0[3].tSize.nCountSize = -1;
            g_0000000141C3E4A0[3].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[4].szName = "hoveredFrame";
            g_0000000141C3E4A0[4].nKind = 0;
            g_0000000141C3E4A0[4].nOffset = 0x6F0;
            g_0000000141C3E4A0[4].pType = nullptr;
            g_0000000141C3E4A0[4].tSize.nSize = 4;
            g_0000000141C3E4A0[4].tSize.nCountSize = -1;
            g_0000000141C3E4A0[4].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[5].szName = "disabledFrame";
            g_0000000141C3E4A0[5].nKind = 0;
            g_0000000141C3E4A0[5].nOffset = 0x6F4;
            g_0000000141C3E4A0[5].pType = nullptr;
            g_0000000141C3E4A0[5].tSize.nSize = 4;
            g_0000000141C3E4A0[5].tSize.nCountSize = -1;
            g_0000000141C3E4A0[5].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[6].szName = "disabledTint";
            g_0000000141C3E4A0[6].nKind = 4;
            g_0000000141C3E4A0[6].nOffset = 0x6F8;
            g_0000000141C3E4A0[6].pType = (const void*)sub_00000001405F6130("Color");
            g_0000000141C3E4A0[6].tSize.nSize = 0x10;
            g_0000000141C3E4A0[6].tSize.nCountSize = -1;
            g_0000000141C3E4A0[6].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[7].szName = "text";
            g_0000000141C3E4A0[7].nKind = 4;
            g_0000000141C3E4A0[7].nOffset = 0x718;
            g_0000000141C3E4A0[7].pType = (const void*)sub_00000001405F6130("TextBoxWidget");
            g_0000000141C3E4A0[7].tSize.nSize = 0x230;
            g_0000000141C3E4A0[7].tSize.nCountSize = -1;
            g_0000000141C3E4A0[7].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[8].szName = "textColor";
            g_0000000141C3E4A0[8].nKind = 4;
            g_0000000141C3E4A0[8].nOffset = 0x95C;
            g_0000000141C3E4A0[8].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3E4A0[8].tSize.nSize = 0x10;
            g_0000000141C3E4A0[8].tSize.nCountSize = -1;
            g_0000000141C3E4A0[8].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[9].szName = "textDisabledColor";
            g_0000000141C3E4A0[9].nKind = 4;
            g_0000000141C3E4A0[9].nOffset = 0x96C;
            g_0000000141C3E4A0[9].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3E4A0[9].tSize.nSize = 0x10;
            g_0000000141C3E4A0[9].tSize.nCountSize = -1;
            g_0000000141C3E4A0[9].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[10].szName = "textHoverColor";
            g_0000000141C3E4A0[10].nKind = 4;
            g_0000000141C3E4A0[10].nOffset = 0x97C;
            g_0000000141C3E4A0[10].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3E4A0[10].tSize.nSize = 0x10;
            g_0000000141C3E4A0[10].tSize.nCountSize = -1;
            g_0000000141C3E4A0[10].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[11].szName = "textString";
            g_0000000141C3E4A0[11].nKind = 3;
            g_0000000141C3E4A0[11].nOffset = 0x990;
            g_0000000141C3E4A0[11].pType = nullptr;
            g_0000000141C3E4A0[11].tSize.nSize = 0x28;
            g_0000000141C3E4A0[11].tSize.nCountSize = -1;
            g_0000000141C3E4A0[11].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[12].szName = "pressLabelOffset";
            g_0000000141C3E4A0[12].nKind = 4;
            g_0000000141C3E4A0[12].nOffset = 0x948;
            g_0000000141C3E4A0[12].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3E4A0[12].tSize.nSize = 8;
            g_0000000141C3E4A0[12].tSize.nCountSize = -1;
            g_0000000141C3E4A0[12].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[13].szName = "tooltipColor";
            g_0000000141C3E4A0[13].nKind = 4;
            g_0000000141C3E4A0[13].nOffset = 0x9D0;
            g_0000000141C3E4A0[13].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3E4A0[13].tSize.nSize = 0x10;
            g_0000000141C3E4A0[13].tSize.nCountSize = -1;
            g_0000000141C3E4A0[13].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[14].szName = "disabledTooltipString";
            g_0000000141C3E4A0[14].nKind = 3;
            g_0000000141C3E4A0[14].nOffset = 0xA08;
            g_0000000141C3E4A0[14].pType = nullptr;
            g_0000000141C3E4A0[14].tSize.nSize = 0x28;
            g_0000000141C3E4A0[14].tSize.nCountSize = -1;
            g_0000000141C3E4A0[14].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[15].szName = "tooltipOffset";
            g_0000000141C3E4A0[15].nKind = 4;
            g_0000000141C3E4A0[15].nOffset = 0xA30;
            g_0000000141C3E4A0[15].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3E4A0[15].tSize.nSize = 8;
            g_0000000141C3E4A0[15].tSize.nCountSize = -1;
            g_0000000141C3E4A0[15].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[16].szName = "tooltipIsTopAligned";
            g_0000000141C3E4A0[16].nKind = 1;
            g_0000000141C3E4A0[16].nOffset = 0xA38;
            g_0000000141C3E4A0[16].pType = nullptr;
            g_0000000141C3E4A0[16].tSize.nSize = 1;
            g_0000000141C3E4A0[16].tSize.nCountSize = -1;
            g_0000000141C3E4A0[16].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[17].szName = "sound";
            g_0000000141C3E4A0[17].nKind = 3;
            g_0000000141C3E4A0[17].nOffset = 0xA40;
            g_0000000141C3E4A0[17].pType = nullptr;
            g_0000000141C3E4A0[17].tSize.nSize = 0x28;
            g_0000000141C3E4A0[17].tSize.nCountSize = -1;
            g_0000000141C3E4A0[17].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[18].szName = "multiFrame";
            g_0000000141C3E4A0[18].nKind = 1;
            g_0000000141C3E4A0[18].nOffset = 0xA70;
            g_0000000141C3E4A0[18].pType = nullptr;
            g_0000000141C3E4A0[18].tSize.nSize = 1;
            g_0000000141C3E4A0[18].tSize.nCountSize = -1;
            g_0000000141C3E4A0[18].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[19].szName = "fontType";
            g_0000000141C3E4A0[19].nKind = 5;
            g_0000000141C3E4A0[19].nOffset = 0x9B8;
            g_0000000141C3E4A0[19].pType = (const void*)sub_00000001405F6130("EFONTTYPE");
            g_0000000141C3E4A0[19].tSize.nSize = 4;
            g_0000000141C3E4A0[19].tSize.nCountSize = -1;
            g_0000000141C3E4A0[19].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[20].szName = "pointSize";
            g_0000000141C3E4A0[20].nKind = 0;
            g_0000000141C3E4A0[20].nOffset = 0x9BC;
            g_0000000141C3E4A0[20].pType = nullptr;
            g_0000000141C3E4A0[20].tSize.nSize = 4;
            g_0000000141C3E4A0[20].tSize.nCountSize = -1;
            g_0000000141C3E4A0[20].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[21].szName = "textMargin";
            g_0000000141C3E4A0[21].nKind = 4;
            g_0000000141C3E4A0[21].nOffset = 0x9C0;
            g_0000000141C3E4A0[21].pType = (const void*)sub_00000001405F6130("IntRectMargin");
            g_0000000141C3E4A0[21].tSize.nSize = 0x10;
            g_0000000141C3E4A0[21].tSize.nCountSize = -1;
            g_0000000141C3E4A0[21].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[22].szName = "acceptsReturnKey";
            g_0000000141C3E4A0[22].nKind = 1;
            g_0000000141C3E4A0[22].nOffset = 0x57B;
            g_0000000141C3E4A0[22].pType = nullptr;
            g_0000000141C3E4A0[22].tSize.nSize = 1;
            g_0000000141C3E4A0[22].tSize.nCountSize = -1;
            g_0000000141C3E4A0[22].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[23].szName = "acceptsEscKeyEverywhere";
            g_0000000141C3E4A0[23].nKind = 1;
            g_0000000141C3E4A0[23].nOffset = 0x57C;
            g_0000000141C3E4A0[23].pType = nullptr;
            g_0000000141C3E4A0[23].tSize.nSize = 1;
            g_0000000141C3E4A0[23].tSize.nCountSize = -1;
            g_0000000141C3E4A0[23].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[24].szName = "forceTextLeftAlignment";
            g_0000000141C3E4A0[24].nKind = 1;
            g_0000000141C3E4A0[24].nOffset = 0x958;
            g_0000000141C3E4A0[24].pType = nullptr;
            g_0000000141C3E4A0[24].tSize.nSize = 1;
            g_0000000141C3E4A0[24].tSize.nCountSize = -1;
            g_0000000141C3E4A0[24].tSize.nCountOffset = -1;
            g_0000000141C3E4A0[25].szName = "controllerRequireHold";
            g_0000000141C3E4A0[25].nKind = 1;
            g_0000000141C3E4A0[25].nOffset = 0x57D;
            g_0000000141C3E4A0[25].pType = nullptr;
            g_0000000141C3E4A0[25].tSize.nSize = 1;
            g_0000000141C3E4A0[25].tSize.nCountSize = -1;
            g_0000000141C3E4A0[25].tSize.nCountOffset = -1;
            new (&g_0000000141C3E4A0[26]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F709F4);
        }
    }
    if (g_0000000141F709F0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F709F0);
        if (g_0000000141F709F0 == -1)
        {
            new (&g_0000000141F709C8) ButtonWidget_00000001405FC760("ButtonWidget", (long long)sub_00000001405F6130("FocusableWidget"), g_0000000141C3E4A0);
            atexit(sub_00000001415285A0);
            crt::_Init_thread_footer(&g_0000000141F709F0);
        }
    }
    return (WidgetType*)&g_0000000141F709C8;
}

