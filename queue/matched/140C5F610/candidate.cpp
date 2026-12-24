#include <new>
// The HelpPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416AAE18[];   // 0x00000001416AAE18

struct HelpPanel_0000000140C5F610 : EnumType_0000000140122310
{
    HelpPanel_0000000140C5F610(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416AAE18;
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
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141546F80, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141546F80();   // 0x0000000141546F80

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C46020[];   // 0x0000000141C46020
extern void* g_000000014252B260;   // 0x000000014252B260
extern int g_000000014252B228;   // 0x000000014252B228
extern int g_000000014252B288;   // 0x000000014252B288

// 0x0000000140C5F610
EnumType_0000000140122310* sub_0000000140C5F610()
{
    if (g_000000014252B228 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014252B228);
        if (g_000000014252B228 == -1)
        {
            g_0000000141C46020[0].nKind = 3;
            g_0000000141C46020[0].nOffset = 0x1CCF8;
            g_0000000141C46020[0].pType = nullptr;
            g_0000000141C46020[0].tSize.nSize = 0x28;
            g_0000000141C46020[0].tSize.nCountSize = -1;
            g_0000000141C46020[0].tSize.nCountOffset = -1;
            g_0000000141C46020[1].szName = "controllerXboxSeriesXFilename";
            g_0000000141C46020[1].nKind = 3;
            g_0000000141C46020[1].nOffset = 0x1CD20;
            g_0000000141C46020[1].pType = nullptr;
            g_0000000141C46020[1].tSize.nSize = 0x28;
            g_0000000141C46020[1].tSize.nCountSize = -1;
            g_0000000141C46020[1].tSize.nCountOffset = -1;
            g_0000000141C46020[2].szName = "controllerDualshock4Filename";
            g_0000000141C46020[2].nKind = 3;
            g_0000000141C46020[2].nOffset = 0x1CD48;
            g_0000000141C46020[2].pType = nullptr;
            g_0000000141C46020[2].tSize.nSize = 0x28;
            g_0000000141C46020[2].tSize.nCountSize = -1;
            g_0000000141C46020[2].tSize.nCountOffset = -1;
            g_0000000141C46020[3].szName = "controllerDualsenseFilename";
            g_0000000141C46020[3].nKind = 3;
            g_0000000141C46020[3].nOffset = 0x1CD70;
            g_0000000141C46020[3].pType = nullptr;
            g_0000000141C46020[3].tSize.nSize = 0x28;
            g_0000000141C46020[3].tSize.nCountSize = -1;
            g_0000000141C46020[3].tSize.nCountOffset = -1;
            g_0000000141C46020[4].szName = "controllerSwitchFullFilename";
            g_0000000141C46020[4].nKind = 3;
            g_0000000141C46020[4].nOffset = 0x1CD98;
            g_0000000141C46020[4].pType = nullptr;
            g_0000000141C46020[4].tSize.nSize = 0x28;
            g_0000000141C46020[4].tSize.nCountSize = -1;
            g_0000000141C46020[4].tSize.nCountOffset = -1;
            g_0000000141C46020[5].szName = "controllerSwitchDualFilename";
            g_0000000141C46020[5].nKind = 3;
            g_0000000141C46020[5].nOffset = 0x1CDC0;
            g_0000000141C46020[5].pType = nullptr;
            g_0000000141C46020[5].tSize.nSize = 0x28;
            g_0000000141C46020[5].tSize.nCountSize = -1;
            g_0000000141C46020[5].tSize.nCountOffset = -1;
            g_0000000141C46020[6].szName = "controllerSwitchSingleFilename";
            g_0000000141C46020[6].nKind = 3;
            g_0000000141C46020[6].nOffset = 0x1CDE8;
            g_0000000141C46020[6].pType = nullptr;
            g_0000000141C46020[6].tSize.nSize = 0x28;
            g_0000000141C46020[6].tSize.nCountSize = -1;
            g_0000000141C46020[6].tSize.nCountOffset = -1;
            g_0000000141C46020[7].szName = "controllerSwitchHandheldFilename";
            g_0000000141C46020[7].nKind = 3;
            g_0000000141C46020[7].nOffset = 0x1CE10;
            g_0000000141C46020[7].pType = nullptr;
            g_0000000141C46020[7].tSize.nSize = 0x28;
            g_0000000141C46020[7].tSize.nCountSize = -1;
            g_0000000141C46020[7].tSize.nCountOffset = -1;
            g_0000000141C46020[8].szName = "controllerXboxString";
            g_0000000141C46020[8].nKind = 3;
            g_0000000141C46020[8].nOffset = 0x1CE38;
            g_0000000141C46020[8].pType = nullptr;
            g_0000000141C46020[8].tSize.nSize = 0x28;
            g_0000000141C46020[8].tSize.nCountSize = -1;
            g_0000000141C46020[8].tSize.nCountOffset = -1;
            g_0000000141C46020[9].szName = "controllerXboxSeriesXString";
            g_0000000141C46020[9].nKind = 3;
            g_0000000141C46020[9].nOffset = 0x1CE60;
            g_0000000141C46020[9].pType = nullptr;
            g_0000000141C46020[9].tSize.nSize = 0x28;
            g_0000000141C46020[9].tSize.nCountSize = -1;
            g_0000000141C46020[9].tSize.nCountOffset = -1;
            g_0000000141C46020[10].szName = "controllerDualshock4String";
            g_0000000141C46020[10].nKind = 3;
            g_0000000141C46020[10].nOffset = 0x1CE88;
            g_0000000141C46020[10].pType = nullptr;
            g_0000000141C46020[10].tSize.nSize = 0x28;
            g_0000000141C46020[10].tSize.nCountSize = -1;
            g_0000000141C46020[10].tSize.nCountOffset = -1;
            g_0000000141C46020[11].szName = "controllerDualsenseString";
            g_0000000141C46020[11].nKind = 3;
            g_0000000141C46020[11].nOffset = 0x1CEB0;
            g_0000000141C46020[11].pType = nullptr;
            g_0000000141C46020[11].tSize.nSize = 0x28;
            g_0000000141C46020[11].tSize.nCountSize = -1;
            g_0000000141C46020[11].tSize.nCountOffset = -1;
            g_0000000141C46020[12].szName = "controllerSwitchFullString";
            g_0000000141C46020[12].nKind = 3;
            g_0000000141C46020[12].nOffset = 0x1CED8;
            g_0000000141C46020[12].pType = nullptr;
            g_0000000141C46020[12].tSize.nSize = 0x28;
            g_0000000141C46020[12].tSize.nCountSize = -1;
            g_0000000141C46020[12].tSize.nCountOffset = -1;
            g_0000000141C46020[13].szName = "controllerSwitchDualString";
            g_0000000141C46020[13].nKind = 3;
            g_0000000141C46020[13].nOffset = 0x1CF00;
            g_0000000141C46020[13].pType = nullptr;
            g_0000000141C46020[13].tSize.nSize = 0x28;
            g_0000000141C46020[13].tSize.nCountSize = -1;
            g_0000000141C46020[13].tSize.nCountOffset = -1;
            g_0000000141C46020[14].szName = "controllerSwitchSingleString";
            g_0000000141C46020[14].nKind = 3;
            g_0000000141C46020[14].nOffset = 0x1CF28;
            g_0000000141C46020[14].pType = nullptr;
            g_0000000141C46020[14].tSize.nSize = 0x28;
            g_0000000141C46020[14].tSize.nCountSize = -1;
            g_0000000141C46020[14].tSize.nCountOffset = -1;
            g_0000000141C46020[15].szName = "controllerSwitchHandheldString";
            g_0000000141C46020[15].nKind = 3;
            g_0000000141C46020[15].nOffset = 0x1CF50;
            g_0000000141C46020[15].pType = nullptr;
            g_0000000141C46020[15].tSize.nSize = 0x28;
            g_0000000141C46020[15].tSize.nCountSize = -1;
            g_0000000141C46020[15].tSize.nCountOffset = -1;
            g_0000000141C46020[16].szName = "childFormats";
            g_0000000141C46020[16].nKind = 4;
            g_0000000141C46020[16].nOffset = 0x170;
            g_0000000141C46020[16].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[16].tSize.nSize = 0xA8;
            g_0000000141C46020[16].tSize.nCountSize = 0x46;
            g_0000000141C46020[16].tSize.nCountOffset = 0x168;
            g_0000000141C46020[17].szName = "childFormats640";
            g_0000000141C46020[17].nKind = 4;
            g_0000000141C46020[17].nOffset = 0x2F60;
            g_0000000141C46020[17].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[17].tSize.nSize = 0xA8;
            g_0000000141C46020[17].tSize.nCountSize = 0x46;
            g_0000000141C46020[17].tSize.nCountOffset = 0x16C;
            g_0000000141C46020[18].szName = "childFormatsXbox";
            g_0000000141C46020[18].nKind = 4;
            g_0000000141C46020[18].nOffset = 0x5D70;
            g_0000000141C46020[18].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[18].tSize.nSize = 0xA8;
            g_0000000141C46020[18].tSize.nCountSize = 0x46;
            g_0000000141C46020[18].tSize.nCountOffset = 0x5D50;
            g_0000000141C46020[19].szName = "childFormatsXboxSeriesX";
            g_0000000141C46020[19].nKind = 4;
            g_0000000141C46020[19].nOffset = 0x8B60;
            g_0000000141C46020[19].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[19].tSize.nSize = 0xA8;
            g_0000000141C46020[19].tSize.nCountSize = 0x46;
            g_0000000141C46020[19].tSize.nCountOffset = 0x5D54;
            g_0000000141C46020[20].szName = "childFormatsDualshock4";
            g_0000000141C46020[20].nKind = 4;
            g_0000000141C46020[20].nOffset = 0xB950;
            g_0000000141C46020[20].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[20].tSize.nSize = 0xA8;
            g_0000000141C46020[20].tSize.nCountSize = 0x46;
            g_0000000141C46020[20].tSize.nCountOffset = 0x5D58;
            g_0000000141C46020[21].szName = "childFormatsDualsense";
            g_0000000141C46020[21].nKind = 4;
            g_0000000141C46020[21].nOffset = 0xE740;
            g_0000000141C46020[21].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[21].tSize.nSize = 0xA8;
            g_0000000141C46020[21].tSize.nCountSize = 0x46;
            g_0000000141C46020[21].tSize.nCountOffset = 0x5D5C;
            g_0000000141C46020[22].szName = "childFormatsSwitchFullkey";
            g_0000000141C46020[22].nKind = 4;
            g_0000000141C46020[22].nOffset = 0x11530;
            g_0000000141C46020[22].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[22].tSize.nSize = 0xA8;
            g_0000000141C46020[22].tSize.nCountSize = 0x46;
            g_0000000141C46020[22].tSize.nCountOffset = 0x5D60;
            g_0000000141C46020[23].szName = "childFormatsSwitchDualJoyCon";
            g_0000000141C46020[23].nKind = 4;
            g_0000000141C46020[23].nOffset = 0x14320;
            g_0000000141C46020[23].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[23].tSize.nSize = 0xA8;
            g_0000000141C46020[23].tSize.nCountSize = 0x46;
            g_0000000141C46020[23].tSize.nCountOffset = 0x5D64;
            g_0000000141C46020[24].szName = "childFormatsSwitchSingleJoyCon";
            g_0000000141C46020[24].nKind = 4;
            g_0000000141C46020[24].nOffset = 0x17110;
            g_0000000141C46020[24].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[24].tSize.nSize = 0xA8;
            g_0000000141C46020[24].tSize.nCountSize = 0x46;
            g_0000000141C46020[24].tSize.nCountOffset = 0x5D68;
            g_0000000141C46020[25].szName = "childFormatsSwitchHandheld";
            g_0000000141C46020[25].nKind = 4;
            g_0000000141C46020[25].nOffset = 0x19F00;
            g_0000000141C46020[25].pType = (const void*)sub_00000001405F6130("HelpPanelChildFormat");
            g_0000000141C46020[25].tSize.nSize = 0xA8;
            g_0000000141C46020[25].tSize.nCountSize = 0x46;
            g_0000000141C46020[25].tSize.nCountOffset = 0x5D6C;
            new (&g_0000000141C46020[26]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014252B228);
        }
    }
    if (g_000000014252B288 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014252B288);
        if (g_000000014252B288 == -1)
        {
            new (&g_000000014252B260) HelpPanel_0000000140C5F610("HelpPanel", (long long)sub_00000001405F6130("Panel"), g_0000000141C46020);
            atexit(sub_0000000141546F80);
            crt::_Init_thread_footer(&g_000000014252B288);
        }
    }
    return (EnumType_0000000140122310*)&g_000000014252B260;
}

