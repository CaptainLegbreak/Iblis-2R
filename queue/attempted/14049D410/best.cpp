#include <new>
// The GameCreatorPanel UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_000000014164B040[];   // 0x000000014164B040

struct GameCreatorPanel_000000014049D410 : EnumType_0000000140122310
{
    GameCreatorPanel_000000014049D410(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_000000014164B040;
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
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141525C00, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141525C00();   // 0x0000000141525C00

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3CC80[];   // 0x0000000141C3CC80
extern void* g_0000000141EA6F80;   // 0x0000000141EA6F80
extern int g_0000000141EA6FA8;   // 0x0000000141EA6FA8
extern int g_0000000141EA6FAC;   // 0x0000000141EA6FAC

// 0x000000014049D410
EnumType_0000000140122310* sub_000000014049D410()
{
    if (g_0000000141EA6FA8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA6FA8);
        if (g_0000000141EA6FA8 == -1)
        {
            g_0000000141C3CC80[0].nKind = 3;
            g_0000000141C3CC80[0].nOffset = 0x168;
            g_0000000141C3CC80[0].pType = nullptr;
            g_0000000141C3CC80[0].tSize.nSize = 0x28;
            g_0000000141C3CC80[0].tSize.nCountSize = 9;
            g_0000000141C3CC80[0].tSize.nCountOffset = -1;
            g_0000000141C3CC80[1].szName = "disabledActFontColor";
            g_0000000141C3CC80[1].nKind = 4;
            g_0000000141C3CC80[1].nOffset = 0x394;
            g_0000000141C3CC80[1].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3CC80[1].tSize.nSize = 0x10;
            g_0000000141C3CC80[1].tSize.nCountSize = -1;
            g_0000000141C3CC80[1].tSize.nCountOffset = -1;
            g_0000000141C3CC80[2].szName = "selectedActFontColor";
            g_0000000141C3CC80[2].nKind = 4;
            g_0000000141C3CC80[2].nOffset = 0x3A4;
            g_0000000141C3CC80[2].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3CC80[2].tSize.nSize = 0x10;
            g_0000000141C3CC80[2].tSize.nCountSize = -1;
            g_0000000141C3CC80[2].tSize.nCountOffset = -1;
            g_0000000141C3CC80[3].szName = "unselectedActFontColor";
            g_0000000141C3CC80[3].nKind = 4;
            g_0000000141C3CC80[3].nOffset = 0x3B4;
            g_0000000141C3CC80[3].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3CC80[3].tSize.nSize = 0x10;
            g_0000000141C3CC80[3].tSize.nCountSize = -1;
            g_0000000141C3CC80[3].tSize.nCountOffset = -1;
            g_0000000141C3CC80[4].szName = "questButtonFocusIndicatorFilename";
            g_0000000141C3CC80[4].nKind = 3;
            g_0000000141C3CC80[4].nOffset = 0x2D8;
            g_0000000141C3CC80[4].pType = nullptr;
            g_0000000141C3CC80[4].tSize.nSize = 0x28;
            g_0000000141C3CC80[4].tSize.nCountSize = -1;
            g_0000000141C3CC80[4].tSize.nCountOffset = -1;
            g_0000000141C3CC80[5].szName = "questButtonFocusIndicatorOffset";
            g_0000000141C3CC80[5].nKind = 4;
            g_0000000141C3CC80[5].nOffset = 0x300;
            g_0000000141C3CC80[5].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3CC80[5].tSize.nSize = 8;
            g_0000000141C3CC80[5].tSize.nCountSize = -1;
            g_0000000141C3CC80[5].tSize.nCountOffset = -1;
            g_0000000141C3CC80[6].szName = "option1Legend";
            g_0000000141C3CC80[6].nKind = 3;
            g_0000000141C3CC80[6].nOffset = 0x308;
            g_0000000141C3CC80[6].pType = nullptr;
            g_0000000141C3CC80[6].tSize.nSize = 0x28;
            g_0000000141C3CC80[6].tSize.nCountSize = -1;
            g_0000000141C3CC80[6].tSize.nCountOffset = -1;
            g_0000000141C3CC80[7].szName = "option2Legend";
            g_0000000141C3CC80[7].nKind = 3;
            g_0000000141C3CC80[7].nOffset = 0x330;
            g_0000000141C3CC80[7].pType = nullptr;
            g_0000000141C3CC80[7].tSize.nSize = 0x28;
            g_0000000141C3CC80[7].tSize.nCountSize = -1;
            g_0000000141C3CC80[7].tSize.nCountOffset = -1;
            g_0000000141C3CC80[8].szName = "isGameNameFilter";
            g_0000000141C3CC80[8].nKind = 1;
            g_0000000141C3CC80[8].nOffset = 0x358;
            g_0000000141C3CC80[8].pType = nullptr;
            g_0000000141C3CC80[8].tSize.nSize = 1;
            g_0000000141C3CC80[8].tSize.nCountSize = -1;
            g_0000000141C3CC80[8].tSize.nCountOffset = -1;
            g_0000000141C3CC80[9].szName = "shiftStatusIconPosition1";
            g_0000000141C3CC80[9].nKind = 4;
            g_0000000141C3CC80[9].nOffset = 0x460;
            g_0000000141C3CC80[9].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3CC80[9].tSize.nSize = 8;
            g_0000000141C3CC80[9].tSize.nCountSize = -1;
            g_0000000141C3CC80[9].tSize.nCountOffset = -1;
            g_0000000141C3CC80[10].szName = "shiftStatusIconPosition2";
            g_0000000141C3CC80[10].nKind = 4;
            g_0000000141C3CC80[10].nOffset = 0x468;
            g_0000000141C3CC80[10].pType = (const void*)sub_00000001405F6130("IntPoint");
            g_0000000141C3CC80[10].tSize.nSize = 8;
            g_0000000141C3CC80[10].tSize.nCountSize = -1;
            g_0000000141C3CC80[10].tSize.nCountOffset = -1;
            g_0000000141C3CC80[11].szName = "sound";
            g_0000000141C3CC80[11].nKind = 3;
            g_0000000141C3CC80[11].nOffset = 0x360;
            g_0000000141C3CC80[11].pType = nullptr;
            g_0000000141C3CC80[11].tSize.nSize = 0x28;
            g_0000000141C3CC80[11].tSize.nCountSize = -1;
            g_0000000141C3CC80[11].tSize.nCountOffset = -1;
            new (&g_0000000141C3CC80[12]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141EA6FA8);
        }
    }
    if (g_0000000141EA6FAC > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA6FAC);
        if (g_0000000141EA6FAC == -1)
        {
            new (&g_0000000141EA6F80) GameCreatorPanel_000000014049D410("GameCreatorPanel", (long long)sub_00000001405F6130("Panel"), g_0000000141C3CC80);
            atexit(sub_0000000141525C00);
            crt::_Init_thread_footer(&g_0000000141EA6FAC);
        }
    }
    return (EnumType_0000000140122310*)&g_0000000141EA6F80;
}

