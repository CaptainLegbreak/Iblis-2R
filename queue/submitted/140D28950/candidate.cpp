#include <new>
// The LobbyBackgroundPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014179D380[];   // 0x000000014179D380

struct LobbyBackgroundPanel_0000000140D28950 : EnumType_000000014014D5A0
{
    LobbyBackgroundPanel_0000000140D28950(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179D380;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415D72F0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415D72F0();   // 0x00000001415D72F0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D36D40[];   // 0x0000000141D36D40
extern void* g_0000000142620B10;   // 0x0000000142620B10
extern int g_0000000142620B38;   // 0x0000000142620B38
extern int g_0000000142620B08;   // 0x0000000142620B08

// 0x0000000140D28950
EnumType_000000014014D5A0* sub_0000000140D28950()
{
    if (g_0000000142620B38 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142620B38);
        if (g_0000000142620B38 == -1)
        {
            g_0000000141D36D40[0].nKind = 0;
            g_0000000141D36D40[0].nOffset = 0x228;
            g_0000000141D36D40[0].pType = nullptr;
            g_0000000141D36D40[0].tSize.nSize = 4;
            g_0000000141D36D40[0].tSize.nCountSize = -1;
            g_0000000141D36D40[0].tSize.nCountOffset = -1;
            g_0000000141D36D40[1].szName = "lobbyTabs";
            g_0000000141D36D40[1].nKind = 3;
            g_0000000141D36D40[1].nOffset = 0x168;
            g_0000000141D36D40[1].pType = nullptr;
            g_0000000141D36D40[1].tSize.nSize = 0x28;
            g_0000000141D36D40[1].tSize.nCountSize = 3;
            g_0000000141D36D40[1].tSize.nCountOffset = -1;
            g_0000000141D36D40[2].szName = "leftRect";
            g_0000000141D36D40[2].nKind = 4;
            g_0000000141D36D40[2].nOffset = 0x22C;
            g_0000000141D36D40[2].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[2].tSize.nSize = 0x10;
            g_0000000141D36D40[2].tSize.nCountSize = -1;
            g_0000000141D36D40[2].tSize.nCountOffset = -1;
            g_0000000141D36D40[3].szName = "leftRectNarrow";
            g_0000000141D36D40[3].nKind = 4;
            g_0000000141D36D40[3].nOffset = 0x23C;
            g_0000000141D36D40[3].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[3].tSize.nSize = 0x10;
            g_0000000141D36D40[3].tSize.nCountSize = -1;
            g_0000000141D36D40[3].tSize.nCountOffset = -1;
            g_0000000141D36D40[4].szName = "rightRect";
            g_0000000141D36D40[4].nKind = 4;
            g_0000000141D36D40[4].nOffset = 0x24C;
            g_0000000141D36D40[4].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[4].tSize.nSize = 0x10;
            g_0000000141D36D40[4].tSize.nCountSize = -1;
            g_0000000141D36D40[4].tSize.nCountOffset = -1;
            g_0000000141D36D40[5].szName = "rightRectNarrow";
            g_0000000141D36D40[5].nKind = 4;
            g_0000000141D36D40[5].nOffset = 0x25C;
            g_0000000141D36D40[5].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[5].tSize.nSize = 0x10;
            g_0000000141D36D40[5].tSize.nCountSize = -1;
            g_0000000141D36D40[5].tSize.nCountOffset = -1;
            g_0000000141D36D40[6].szName = "rightSubpanelRect";
            g_0000000141D36D40[6].nKind = 4;
            g_0000000141D36D40[6].nOffset = 0x26C;
            g_0000000141D36D40[6].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[6].tSize.nSize = 0x10;
            g_0000000141D36D40[6].tSize.nCountSize = -1;
            g_0000000141D36D40[6].tSize.nCountOffset = -1;
            g_0000000141D36D40[7].szName = "rightSubpanelRectNarrow";
            g_0000000141D36D40[7].nKind = 4;
            g_0000000141D36D40[7].nOffset = 0x27C;
            g_0000000141D36D40[7].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D36D40[7].tSize.nSize = 0x10;
            g_0000000141D36D40[7].tSize.nCountSize = -1;
            g_0000000141D36D40[7].tSize.nCountOffset = -1;
            g_0000000141D36D40[8].szName = "tutorialRects";
            g_0000000141D36D40[8].nKind = 4;
            g_0000000141D36D40[8].nOffset = 0x28C;
            g_0000000141D36D40[8].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D36D40[8].tSize.nSize = 8;
            g_0000000141D36D40[8].tSize.nCountSize = 8;
            g_0000000141D36D40[8].tSize.nCountOffset = 0x30C;
            g_0000000141D36D40[9].szName = "tutorialNarrowRects";
            g_0000000141D36D40[9].nKind = 4;
            g_0000000141D36D40[9].nOffset = 0x2CC;
            g_0000000141D36D40[9].pType = (const void*)sub_0000000140665A70("IntPoint");
            g_0000000141D36D40[9].tSize.nSize = 8;
            g_0000000141D36D40[9].tSize.nCountSize = 8;
            g_0000000141D36D40[9].tSize.nCountOffset = 0x310;
            g_0000000141D36D40[10].szName = "playerClassScale";
            g_0000000141D36D40[10].nKind = 4;
            g_0000000141D36D40[10].nOffset = 0x1E0;
            g_0000000141D36D40[10].pType = (const void*)sub_0000000140665A70("PlayerClassScale");
            g_0000000141D36D40[10].tSize.nSize = 8;
            g_0000000141D36D40[10].tSize.nCountSize = 8;
            g_0000000141D36D40[10].tSize.nCountOffset = 0x220;
            g_0000000141D36D40[11].szName = "hardcoreCharacterNameColor";
            g_0000000141D36D40[11].nKind = 4;
            g_0000000141D36D40[11].nOffset = 0x314;
            g_0000000141D36D40[11].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D36D40[11].tSize.nSize = 0x10;
            g_0000000141D36D40[11].tSize.nCountSize = -1;
            g_0000000141D36D40[11].tSize.nCountOffset = -1;
            g_0000000141D36D40[12].szName = "deadCharacterTransparency";
            g_0000000141D36D40[12].nKind = 2;
            g_0000000141D36D40[12].nOffset = 0x334;
            g_0000000141D36D40[12].pType = nullptr;
            g_0000000141D36D40[12].tSize.nSize = 4;
            g_0000000141D36D40[12].tSize.nCountSize = -1;
            g_0000000141D36D40[12].tSize.nCountOffset = -1;
            g_0000000141D36D40[13].szName = "deadCharacterTint";
            g_0000000141D36D40[13].nKind = 4;
            g_0000000141D36D40[13].nOffset = 0x338;
            g_0000000141D36D40[13].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D36D40[13].tSize.nSize = 0x10;
            g_0000000141D36D40[13].tSize.nCountSize = -1;
            g_0000000141D36D40[13].tSize.nCountOffset = -1;
            new (&g_0000000141D36D40[14]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000142620B38);
        }
    }
    if (g_0000000142620B08 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142620B08);
        if (g_0000000142620B08 == -1)
        {
            new (&g_0000000142620B10) LobbyBackgroundPanel_0000000140D28950("LobbyBackgroundPanel", (long long)sub_0000000140665A70("Panel"), g_0000000141D36D40);
            atexit(sub_00000001415D72F0);
            crt::_Init_thread_footer(&g_0000000142620B08);
        }
    }
    return (EnumType_000000014014D5A0*)&g_0000000142620B10;
}

