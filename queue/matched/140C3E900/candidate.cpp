#include <new>
// The AutoMapPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416A7F00[];   // 0x00000001416A7F00

struct AutoMapPanel_0000000140C3E900 : EnumType_0000000140122310
{
    AutoMapPanel_0000000140C3E900(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416A7F00;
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
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141546570, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141546570();   // 0x0000000141546570

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C44AF0[];   // 0x0000000141C44AF0
extern void* g_000000014252A9D8;   // 0x000000014252A9D8
extern int g_000000014252A9D4;   // 0x000000014252A9D4
extern int g_000000014252A9D0;   // 0x000000014252A9D0

// 0x0000000140C3E900
EnumType_0000000140122310* sub_0000000140C3E900()
{
    if (g_000000014252A9D4 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014252A9D4);
        if (g_000000014252A9D4 == -1)
        {
            g_0000000141C44AF0[0].nKind = 3;
            g_0000000141C44AF0[0].nOffset = 0x168;
            g_0000000141C44AF0[0].pType = nullptr;
            g_0000000141C44AF0[0].tSize.nSize = 0x28;
            g_0000000141C44AF0[0].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[0].tSize.nCountOffset = 0x3E8;
            g_0000000141C44AF0[1].szName = "miniTilesDefaultFilename";
            g_0000000141C44AF0[1].nKind = 3;
            g_0000000141C44AF0[1].nOffset = 0x3F0;
            g_0000000141C44AF0[1].pType = nullptr;
            g_0000000141C44AF0[1].tSize.nSize = 0x28;
            g_0000000141C44AF0[1].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[1].tSize.nCountOffset = 0x670;
            g_0000000141C44AF0[2].szName = "tilesAct2TownFilename";
            g_0000000141C44AF0[2].nKind = 3;
            g_0000000141C44AF0[2].nOffset = 0x678;
            g_0000000141C44AF0[2].pType = nullptr;
            g_0000000141C44AF0[2].tSize.nSize = 0x28;
            g_0000000141C44AF0[2].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[2].tSize.nCountOffset = 0x8F8;
            g_0000000141C44AF0[3].szName = "miniTilesAct2TownFilename";
            g_0000000141C44AF0[3].nKind = 3;
            g_0000000141C44AF0[3].nOffset = 0x900;
            g_0000000141C44AF0[3].pType = nullptr;
            g_0000000141C44AF0[3].tSize.nSize = 0x28;
            g_0000000141C44AF0[3].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[3].tSize.nCountOffset = 0xB80;
            g_0000000141C44AF0[4].szName = "tilesAct4TownFilename";
            g_0000000141C44AF0[4].nKind = 3;
            g_0000000141C44AF0[4].nOffset = 0xB88;
            g_0000000141C44AF0[4].pType = nullptr;
            g_0000000141C44AF0[4].tSize.nSize = 0x28;
            g_0000000141C44AF0[4].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[4].tSize.nCountOffset = 0xE08;
            g_0000000141C44AF0[5].szName = "miniTilesAct4TownFilename";
            g_0000000141C44AF0[5].nKind = 3;
            g_0000000141C44AF0[5].nOffset = 0xE10;
            g_0000000141C44AF0[5].pType = nullptr;
            g_0000000141C44AF0[5].tSize.nSize = 0x28;
            g_0000000141C44AF0[5].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[5].tSize.nCountOffset = 0x1090;
            g_0000000141C44AF0[6].szName = "tilesAct5TownFilename";
            g_0000000141C44AF0[6].nKind = 3;
            g_0000000141C44AF0[6].nOffset = 0x1098;
            g_0000000141C44AF0[6].pType = nullptr;
            g_0000000141C44AF0[6].tSize.nSize = 0x28;
            g_0000000141C44AF0[6].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[6].tSize.nCountOffset = 0x1318;
            g_0000000141C44AF0[7].szName = "miniTilesAct5TownFilename";
            g_0000000141C44AF0[7].nKind = 3;
            g_0000000141C44AF0[7].nOffset = 0x1320;
            g_0000000141C44AF0[7].pType = nullptr;
            g_0000000141C44AF0[7].tSize.nSize = 0x28;
            g_0000000141C44AF0[7].tSize.nCountSize = 0x10;
            g_0000000141C44AF0[7].tSize.nCountOffset = 0x15A0;
            g_0000000141C44AF0[8].szName = "tileScale";
            g_0000000141C44AF0[8].nKind = 2;
            g_0000000141C44AF0[8].nOffset = 0x15A8;
            g_0000000141C44AF0[8].pType = nullptr;
            g_0000000141C44AF0[8].tSize.nSize = 4;
            g_0000000141C44AF0[8].tSize.nCountSize = -1;
            g_0000000141C44AF0[8].tSize.nCountOffset = -1;
            g_0000000141C44AF0[9].szName = "miniTileScale";
            g_0000000141C44AF0[9].nKind = 2;
            g_0000000141C44AF0[9].nOffset = 0x15AC;
            g_0000000141C44AF0[9].pType = nullptr;
            g_0000000141C44AF0[9].tSize.nSize = 4;
            g_0000000141C44AF0[9].tSize.nCountSize = -1;
            g_0000000141C44AF0[9].tSize.nCountOffset = -1;
            g_0000000141C44AF0[10].szName = "miniScreenSizeFraction";
            g_0000000141C44AF0[10].nKind = 2;
            g_0000000141C44AF0[10].nOffset = 0x15B0;
            g_0000000141C44AF0[10].pType = nullptr;
            g_0000000141C44AF0[10].tSize.nSize = 4;
            g_0000000141C44AF0[10].tSize.nCountSize = -1;
            g_0000000141C44AF0[10].tSize.nCountOffset = -1;
            g_0000000141C44AF0[11].szName = "maxOpacity";
            g_0000000141C44AF0[11].nKind = 2;
            g_0000000141C44AF0[11].nOffset = 0x15B4;
            g_0000000141C44AF0[11].pType = nullptr;
            g_0000000141C44AF0[11].tSize.nSize = 4;
            g_0000000141C44AF0[11].tSize.nCountSize = -1;
            g_0000000141C44AF0[11].tSize.nCountOffset = -1;
            g_0000000141C44AF0[12].szName = "highOpacity";
            g_0000000141C44AF0[12].nKind = 2;
            g_0000000141C44AF0[12].nOffset = 0x15B8;
            g_0000000141C44AF0[12].pType = nullptr;
            g_0000000141C44AF0[12].tSize.nSize = 4;
            g_0000000141C44AF0[12].tSize.nCountSize = -1;
            g_0000000141C44AF0[12].tSize.nCountOffset = -1;
            g_0000000141C44AF0[13].szName = "lowOpacity";
            g_0000000141C44AF0[13].nKind = 2;
            g_0000000141C44AF0[13].nOffset = 0x15BC;
            g_0000000141C44AF0[13].pType = nullptr;
            g_0000000141C44AF0[13].tSize.nSize = 4;
            g_0000000141C44AF0[13].tSize.nCountSize = -1;
            g_0000000141C44AF0[13].tSize.nCountOffset = -1;
            g_0000000141C44AF0[14].szName = "minOpacity";
            g_0000000141C44AF0[14].nKind = 2;
            g_0000000141C44AF0[14].nOffset = 0x15C0;
            g_0000000141C44AF0[14].pType = nullptr;
            g_0000000141C44AF0[14].tSize.nSize = 4;
            g_0000000141C44AF0[14].tSize.nCountSize = -1;
            g_0000000141C44AF0[14].tSize.nCountOffset = -1;
            g_0000000141C44AF0[15].szName = "miniOffsetLeft";
            g_0000000141C44AF0[15].nKind = 4;
            g_0000000141C44AF0[15].nOffset = 0x15C4;
            g_0000000141C44AF0[15].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C44AF0[15].tSize.nSize = 8;
            g_0000000141C44AF0[15].tSize.nCountSize = -1;
            g_0000000141C44AF0[15].tSize.nCountOffset = -1;
            g_0000000141C44AF0[16].szName = "miniOffsetRight";
            g_0000000141C44AF0[16].nKind = 4;
            g_0000000141C44AF0[16].nOffset = 0x15CC;
            g_0000000141C44AF0[16].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C44AF0[16].tSize.nSize = 8;
            g_0000000141C44AF0[16].tSize.nCountSize = -1;
            g_0000000141C44AF0[16].tSize.nCountOffset = -1;
            g_0000000141C44AF0[17].szName = "unitLabelFont";
            g_0000000141C44AF0[17].nKind = 5;
            g_0000000141C44AF0[17].nOffset = 0x15D4;
            g_0000000141C44AF0[17].pType = (const void*)sub_00000001405F6130("EFONTTYPE");
            g_0000000141C44AF0[17].tSize.nSize = 4;
            g_0000000141C44AF0[17].tSize.nCountSize = -1;
            g_0000000141C44AF0[17].tSize.nCountOffset = -1;
            g_0000000141C44AF0[18].szName = "unitLabelOffset";
            g_0000000141C44AF0[18].nKind = 0;
            g_0000000141C44AF0[18].nOffset = 0x15D8;
            g_0000000141C44AF0[18].pType = nullptr;
            g_0000000141C44AF0[18].tSize.nSize = 4;
            g_0000000141C44AF0[18].tSize.nCountSize = -1;
            g_0000000141C44AF0[18].tSize.nCountOffset = -1;
            g_0000000141C44AF0[19].szName = "unitLabelBackgroundOpacity";
            g_0000000141C44AF0[19].nKind = 2;
            g_0000000141C44AF0[19].nOffset = 0x15DC;
            g_0000000141C44AF0[19].pType = nullptr;
            g_0000000141C44AF0[19].tSize.nSize = 4;
            g_0000000141C44AF0[19].tSize.nCountSize = -1;
            g_0000000141C44AF0[19].tSize.nCountOffset = -1;
            new (&g_0000000141C44AF0[20]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014252A9D4);
        }
    }
    if (g_000000014252A9D0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014252A9D0);
        if (g_000000014252A9D0 == -1)
        {
            new (&g_000000014252A9D8) AutoMapPanel_0000000140C3E900("AutoMapPanel", (long long)sub_00000001405F6130("Panel"), g_0000000141C44AF0);
            atexit(sub_0000000141546570);
            crt::_Init_thread_footer(&g_000000014252A9D0);
        }
    }
    return (EnumType_0000000140122310*)&g_000000014252A9D8;
}

