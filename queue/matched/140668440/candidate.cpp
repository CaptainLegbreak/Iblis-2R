#include <new>
// The TabBarWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014173E658[];   // 0x000000014173E658

struct TabBarWidget_0000000140668440 : EnumType_000000014014D5A0
{
    TabBarWidget_0000000140668440(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014173E658;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B6CB0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B6CB0();   // 0x00000001415B6CB0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2CDF0[];   // 0x0000000141D2CDF0
extern void* g_000000014205FD48;   // 0x000000014205FD48
extern int g_000000014205FD40;   // 0x000000014205FD40
extern int g_000000014205FD74;   // 0x000000014205FD74

// 0x0000000140668440
EnumType_000000014014D5A0* sub_0000000140668440()
{
    if (g_000000014205FD40 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FD40);
        if (g_000000014205FD40 == -1)
        {
            g_0000000141D2CDF0[0].nKind = 0;
            g_0000000141D2CDF0[0].nOffset = 0x558;
            g_0000000141D2CDF0[0].pType = nullptr;
            g_0000000141D2CDF0[0].tSize.nSize = 4;
            g_0000000141D2CDF0[0].tSize.nCountSize = -1;
            g_0000000141D2CDF0[0].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[1].szName = "filename";
            g_0000000141D2CDF0[1].nKind = 3;
            g_0000000141D2CDF0[1].nOffset = 0x560;
            g_0000000141D2CDF0[1].pType = nullptr;
            g_0000000141D2CDF0[1].tSize.nSize = 0x28;
            g_0000000141D2CDF0[1].tSize.nCountSize = 4;
            g_0000000141D2CDF0[1].tSize.nCountOffset = 0x600;
            g_0000000141D2CDF0[2].szName = "inactiveFrames";
            g_0000000141D2CDF0[2].nKind = 0;
            g_0000000141D2CDF0[2].nOffset = 0x604;
            g_0000000141D2CDF0[2].pType = nullptr;
            g_0000000141D2CDF0[2].tSize.nSize = 4;
            g_0000000141D2CDF0[2].tSize.nCountSize = 8;
            g_0000000141D2CDF0[2].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[3].szName = "activeFrames";
            g_0000000141D2CDF0[3].nKind = 0;
            g_0000000141D2CDF0[3].nOffset = 0x624;
            g_0000000141D2CDF0[3].pType = nullptr;
            g_0000000141D2CDF0[3].tSize.nSize = 4;
            g_0000000141D2CDF0[3].tSize.nCountSize = 8;
            g_0000000141D2CDF0[3].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[4].szName = "hoveredFrames";
            g_0000000141D2CDF0[4].nKind = 0;
            g_0000000141D2CDF0[4].nOffset = 0x644;
            g_0000000141D2CDF0[4].pType = nullptr;
            g_0000000141D2CDF0[4].tSize.nSize = 4;
            g_0000000141D2CDF0[4].tSize.nCountSize = 8;
            g_0000000141D2CDF0[4].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[5].szName = "disabledFrames";
            g_0000000141D2CDF0[5].nKind = 0;
            g_0000000141D2CDF0[5].nOffset = 0x664;
            g_0000000141D2CDF0[5].pType = nullptr;
            g_0000000141D2CDF0[5].tSize.nSize = 4;
            g_0000000141D2CDF0[5].tSize.nCountSize = 8;
            g_0000000141D2CDF0[5].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[6].szName = "textStrings";
            g_0000000141D2CDF0[6].nKind = 3;
            g_0000000141D2CDF0[6].nOffset = 0x688;
            g_0000000141D2CDF0[6].pType = nullptr;
            g_0000000141D2CDF0[6].tSize.nSize = 0x28;
            g_0000000141D2CDF0[6].tSize.nCountSize = 8;
            g_0000000141D2CDF0[6].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[7].szName = "inactiveTextColor";
            g_0000000141D2CDF0[7].nKind = 4;
            g_0000000141D2CDF0[7].nOffset = 0x7C8;
            g_0000000141D2CDF0[7].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D2CDF0[7].tSize.nSize = 0x10;
            g_0000000141D2CDF0[7].tSize.nCountSize = -1;
            g_0000000141D2CDF0[7].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[8].szName = "activeTextColor";
            g_0000000141D2CDF0[8].nKind = 4;
            g_0000000141D2CDF0[8].nOffset = 0x7D8;
            g_0000000141D2CDF0[8].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D2CDF0[8].tSize.nSize = 0x10;
            g_0000000141D2CDF0[8].tSize.nCountSize = -1;
            g_0000000141D2CDF0[8].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[9].szName = "disabledTextColor";
            g_0000000141D2CDF0[9].nKind = 4;
            g_0000000141D2CDF0[9].nOffset = 0x7E8;
            g_0000000141D2CDF0[9].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D2CDF0[9].tSize.nSize = 0x10;
            g_0000000141D2CDF0[9].tSize.nCountSize = -1;
            g_0000000141D2CDF0[9].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[10].szName = "textStyle";
            g_0000000141D2CDF0[10].nKind = 4;
            g_0000000141D2CDF0[10].nOffset = 0x7F8;
            g_0000000141D2CDF0[10].pType = (const void*)sub_0000000140665A70("D2WinFontStyle");
            g_0000000141D2CDF0[10].tSize.nSize = 0xA0;
            g_0000000141D2CDF0[10].tSize.nCountSize = -1;
            g_0000000141D2CDF0[10].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[11].szName = "tooltipStrings";
            g_0000000141D2CDF0[11].nKind = 3;
            g_0000000141D2CDF0[11].nOffset = 0x898;
            g_0000000141D2CDF0[11].pType = nullptr;
            g_0000000141D2CDF0[11].tSize.nSize = 0x28;
            g_0000000141D2CDF0[11].tSize.nCountSize = 8;
            g_0000000141D2CDF0[11].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[12].szName = "disabledTooltipStrings";
            g_0000000141D2CDF0[12].nKind = 3;
            g_0000000141D2CDF0[12].nOffset = 0x9D8;
            g_0000000141D2CDF0[12].pType = nullptr;
            g_0000000141D2CDF0[12].tSize.nSize = 0x28;
            g_0000000141D2CDF0[12].tSize.nCountSize = 8;
            g_0000000141D2CDF0[12].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[13].szName = "tabSize";
            g_0000000141D2CDF0[13].nKind = 4;
            g_0000000141D2CDF0[13].nOffset = 0xB18;
            g_0000000141D2CDF0[13].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2CDF0[13].tSize.nSize = 8;
            g_0000000141D2CDF0[13].tSize.nCountSize = -1;
            g_0000000141D2CDF0[13].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[14].szName = "tabPadding";
            g_0000000141D2CDF0[14].nKind = 4;
            g_0000000141D2CDF0[14].nOffset = 0xB20;
            g_0000000141D2CDF0[14].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2CDF0[14].tSize.nSize = 8;
            g_0000000141D2CDF0[14].tSize.nCountSize = -1;
            g_0000000141D2CDF0[14].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[15].szName = "tabTextOffset";
            g_0000000141D2CDF0[15].nKind = 4;
            g_0000000141D2CDF0[15].nOffset = 0xB28;
            g_0000000141D2CDF0[15].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2CDF0[15].tSize.nSize = 8;
            g_0000000141D2CDF0[15].tSize.nCountSize = -1;
            g_0000000141D2CDF0[15].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[16].szName = "onSwitchTabMessage";
            g_0000000141D2CDF0[16].nKind = 6;
            g_0000000141D2CDF0[16].nOffset = 0xB30;
            g_0000000141D2CDF0[16].pType = nullptr;
            g_0000000141D2CDF0[16].tSize.nSize = 0x20;
            g_0000000141D2CDF0[16].tSize.nCountSize = -1;
            g_0000000141D2CDF0[16].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[17].szName = "tabMessages";
            g_0000000141D2CDF0[17].nKind = 6;
            g_0000000141D2CDF0[17].nOffset = 0xB50;
            g_0000000141D2CDF0[17].pType = nullptr;
            g_0000000141D2CDF0[17].tSize.nSize = 0x20;
            g_0000000141D2CDF0[17].tSize.nCountSize = 8;
            g_0000000141D2CDF0[17].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[18].szName = "sound";
            g_0000000141D2CDF0[18].nKind = 5;
            g_0000000141D2CDF0[18].nOffset = 0xC50;
            g_0000000141D2CDF0[18].pType = (const void*)sub_0000000140665A70("ESOUND");
            g_0000000141D2CDF0[18].tSize.nSize = 4;
            g_0000000141D2CDF0[18].tSize.nCountSize = -1;
            g_0000000141D2CDF0[18].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[19].szName = "notificationIconTemplate";
            g_0000000141D2CDF0[19].nKind = 4;
            g_0000000141D2CDF0[19].nOffset = 0xC58;
            g_0000000141D2CDF0[19].pType = (const void*)sub_0000000140665A70("ImageWidget");
            g_0000000141D2CDF0[19].tSize.nSize = 0x140;
            g_0000000141D2CDF0[19].tSize.nCountSize = -1;
            g_0000000141D2CDF0[19].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[20].szName = "unavailableTabsLeaveGaps";
            g_0000000141D2CDF0[20].nKind = 1;
            g_0000000141D2CDF0[20].nOffset = 0xD98;
            g_0000000141D2CDF0[20].pType = nullptr;
            g_0000000141D2CDF0[20].tSize.nSize = 1;
            g_0000000141D2CDF0[20].tSize.nCountSize = -1;
            g_0000000141D2CDF0[20].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[21].szName = "tabSizingMethod";
            g_0000000141D2CDF0[21].nKind = 5;
            g_0000000141D2CDF0[21].nOffset = 0xD9C;
            g_0000000141D2CDF0[21].pType = (const void*)sub_0000000140665A70("TabBarSizing");
            g_0000000141D2CDF0[21].tSize.nSize = 4;
            g_0000000141D2CDF0[21].tSize.nCountSize = -1;
            g_0000000141D2CDF0[21].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[22].szName = "enableControllerTabSwitching";
            g_0000000141D2CDF0[22].nKind = 1;
            g_0000000141D2CDF0[22].nOffset = 0xDA0;
            g_0000000141D2CDF0[22].pType = nullptr;
            g_0000000141D2CDF0[22].tSize.nSize = 1;
            g_0000000141D2CDF0[22].tSize.nCountSize = -1;
            g_0000000141D2CDF0[22].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[23].szName = "enableControllerTabIndicators";
            g_0000000141D2CDF0[23].nKind = 1;
            g_0000000141D2CDF0[23].nOffset = 0xDA1;
            g_0000000141D2CDF0[23].pType = nullptr;
            g_0000000141D2CDF0[23].tSize.nSize = 1;
            g_0000000141D2CDF0[23].tSize.nCountSize = -1;
            g_0000000141D2CDF0[23].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[24].szName = "tabRightAction";
            g_0000000141D2CDF0[24].nKind = 5;
            g_0000000141D2CDF0[24].nOffset = 0xDA8;
            g_0000000141D2CDF0[24].pType = (const void*)sub_0000000140665A70("ControllerAction");
            g_0000000141D2CDF0[24].tSize.nSize = 4;
            g_0000000141D2CDF0[24].tSize.nCountSize = -1;
            g_0000000141D2CDF0[24].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[25].szName = "tabLeftAction";
            g_0000000141D2CDF0[25].nKind = 5;
            g_0000000141D2CDF0[25].nOffset = 0xDA4;
            g_0000000141D2CDF0[25].pType = (const void*)sub_0000000140665A70("ControllerAction");
            g_0000000141D2CDF0[25].tSize.nSize = 4;
            g_0000000141D2CDF0[25].tSize.nCountSize = -1;
            g_0000000141D2CDF0[25].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[26].szName = "automaticallyPositionIndicators";
            g_0000000141D2CDF0[26].nKind = 1;
            g_0000000141D2CDF0[26].nOffset = 0xDAC;
            g_0000000141D2CDF0[26].pType = nullptr;
            g_0000000141D2CDF0[26].tSize.nSize = 1;
            g_0000000141D2CDF0[26].tSize.nCountSize = -1;
            g_0000000141D2CDF0[26].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[27].szName = "tabLeftIndicatorPosition";
            g_0000000141D2CDF0[27].nKind = 4;
            g_0000000141D2CDF0[27].nOffset = 0xDB0;
            g_0000000141D2CDF0[27].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2CDF0[27].tSize.nSize = 8;
            g_0000000141D2CDF0[27].tSize.nCountSize = -1;
            g_0000000141D2CDF0[27].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[28].szName = "tabRightIndicatorPosition";
            g_0000000141D2CDF0[28].nKind = 4;
            g_0000000141D2CDF0[28].nOffset = 0xDB8;
            g_0000000141D2CDF0[28].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D2CDF0[28].tSize.nSize = 8;
            g_0000000141D2CDF0[28].tSize.nCountSize = -1;
            g_0000000141D2CDF0[28].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[29].szName = "truncateText";
            g_0000000141D2CDF0[29].nKind = 1;
            g_0000000141D2CDF0[29].nOffset = 0xDC0;
            g_0000000141D2CDF0[29].pType = nullptr;
            g_0000000141D2CDF0[29].tSize.nSize = 1;
            g_0000000141D2CDF0[29].tSize.nCountSize = -1;
            g_0000000141D2CDF0[29].tSize.nCountOffset = -1;
            g_0000000141D2CDF0[30].szName = "showFullTextWhenTabActive";
            g_0000000141D2CDF0[30].nKind = 1;
            g_0000000141D2CDF0[30].nOffset = 0xDC1;
            g_0000000141D2CDF0[30].pType = nullptr;
            g_0000000141D2CDF0[30].tSize.nSize = 1;
            g_0000000141D2CDF0[30].tSize.nCountSize = -1;
            g_0000000141D2CDF0[30].tSize.nCountOffset = -1;
            new (&g_0000000141D2CDF0[31]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014205FD40);
        }
    }
    if (g_000000014205FD74 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FD74);
        if (g_000000014205FD74 == -1)
        {
            new (&g_000000014205FD48) TabBarWidget_0000000140668440("TabBarWidget", (long long)sub_0000000140665A70("FocusableWidget"), g_0000000141D2CDF0);
            atexit(sub_00000001415B6CB0);
            crt::_Init_thread_footer(&g_000000014205FD74);
        }
    }
    return (EnumType_000000014014D5A0*)&g_000000014205FD48;
}

