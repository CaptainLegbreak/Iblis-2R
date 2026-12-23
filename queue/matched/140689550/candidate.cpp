#include <new>
// The CarouselWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141740818[];   // 0x0000000141740818

struct CarouselWidget_0000000140689550 : EnumType_000000014014D5A0
{
    CarouselWidget_0000000140689550(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141740818;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B7160, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B7160();   // 0x00000001415B7160

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2F160[];   // 0x0000000141D2F160
extern void* g_0000000142060218;   // 0x0000000142060218
extern int g_0000000142060244;   // 0x0000000142060244
extern int g_0000000142060240;   // 0x0000000142060240

// 0x0000000140689550
EnumType_000000014014D5A0* sub_0000000140689550()
{
    if (g_0000000142060244 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142060244);
        if (g_0000000142060244 == -1)
        {
            g_0000000141D2F160[0].nKind = 3;
            g_0000000141D2F160[0].nOffset = 0x558;
            g_0000000141D2F160[0].pType = nullptr;
            g_0000000141D2F160[0].tSize.nSize = 0x28;
            g_0000000141D2F160[0].tSize.nCountSize = 0x10;
            g_0000000141D2F160[0].tSize.nCountOffset = 0x7E8;
            g_0000000141D2F160[1].szName = "textClickedChangesState";
            g_0000000141D2F160[1].nKind = 1;
            g_0000000141D2F160[1].nOffset = 0x7F0;
            g_0000000141D2F160[1].pType = nullptr;
            g_0000000141D2F160[1].tSize.nSize = 1;
            g_0000000141D2F160[1].tSize.nCountSize = -1;
            g_0000000141D2F160[1].tSize.nCountOffset = -1;
            g_0000000141D2F160[2].szName = "fontType";
            g_0000000141D2F160[2].nKind = 5;
            g_0000000141D2F160[2].nOffset = 0x8A0;
            g_0000000141D2F160[2].pType = (const void*)sub_0000000140665A70("EFONTTYPE");
            g_0000000141D2F160[2].tSize.nSize = 4;
            g_0000000141D2F160[2].tSize.nCountSize = -1;
            g_0000000141D2F160[2].tSize.nCountOffset = -1;
            g_0000000141D2F160[3].szName = "onUpdateMessage";
            g_0000000141D2F160[3].nKind = 6;
            g_0000000141D2F160[3].nOffset = 0x8A8;
            g_0000000141D2F160[3].pType = nullptr;
            g_0000000141D2F160[3].tSize.nSize = 0x20;
            g_0000000141D2F160[3].tSize.nCountSize = -1;
            g_0000000141D2F160[3].tSize.nCountOffset = -1;
            g_0000000141D2F160[4].szName = "leftBracketFilepath";
            g_0000000141D2F160[4].nKind = 3;
            g_0000000141D2F160[4].nOffset = 0x8D8;
            g_0000000141D2F160[4].pType = nullptr;
            g_0000000141D2F160[4].tSize.nSize = 0x28;
            g_0000000141D2F160[4].tSize.nCountSize = -1;
            g_0000000141D2F160[4].tSize.nCountOffset = -1;
            g_0000000141D2F160[5].szName = "rightBracketFilepath";
            g_0000000141D2F160[5].nKind = 3;
            g_0000000141D2F160[5].nOffset = 0x900;
            g_0000000141D2F160[5].pType = nullptr;
            g_0000000141D2F160[5].tSize.nSize = 0x28;
            g_0000000141D2F160[5].tSize.nCountSize = -1;
            g_0000000141D2F160[5].tSize.nCountOffset = -1;
            g_0000000141D2F160[6].szName = "disabledColor";
            g_0000000141D2F160[6].nKind = 4;
            g_0000000141D2F160[6].nOffset = 0x928;
            g_0000000141D2F160[6].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D2F160[6].tSize.nSize = 0x10;
            g_0000000141D2F160[6].tSize.nCountSize = -1;
            g_0000000141D2F160[6].tSize.nCountOffset = -1;
            g_0000000141D2F160[7].szName = "enabledColor";
            g_0000000141D2F160[7].nKind = 4;
            g_0000000141D2F160[7].nOffset = 0x938;
            g_0000000141D2F160[7].pType = (const void*)sub_0000000140665A70("D2WinFontColor");
            g_0000000141D2F160[7].tSize.nSize = 0x10;
            g_0000000141D2F160[7].tSize.nCountSize = -1;
            g_0000000141D2F160[7].tSize.nCountOffset = -1;
            g_0000000141D2F160[8].szName = "style";
            g_0000000141D2F160[8].nKind = 4;
            g_0000000141D2F160[8].nOffset = 0x800;
            g_0000000141D2F160[8].pType = (const void*)sub_0000000140665A70("D2WinFontStyle");
            g_0000000141D2F160[8].tSize.nSize = 0xA0;
            g_0000000141D2F160[8].tSize.nCountSize = -1;
            g_0000000141D2F160[8].tSize.nCountOffset = -1;
            g_0000000141D2F160[9].szName = "sound";
            g_0000000141D2F160[9].nKind = 3;
            g_0000000141D2F160[9].nOffset = 0x948;
            g_0000000141D2F160[9].pType = nullptr;
            g_0000000141D2F160[9].tSize.nSize = 0x28;
            g_0000000141D2F160[9].tSize.nCountSize = -1;
            g_0000000141D2F160[9].tSize.nCountOffset = -1;
            g_0000000141D2F160[10].szName = "wrapAround";
            g_0000000141D2F160[10].nKind = 1;
            g_0000000141D2F160[10].nOffset = 0x970;
            g_0000000141D2F160[10].pType = nullptr;
            g_0000000141D2F160[10].tSize.nSize = 1;
            g_0000000141D2F160[10].tSize.nCountSize = -1;
            g_0000000141D2F160[10].tSize.nCountOffset = -1;
            g_0000000141D2F160[11].szName = "gapList";
            g_0000000141D2F160[11].nKind = 1;
            g_0000000141D2F160[11].nOffset = 0x971;
            g_0000000141D2F160[11].pType = nullptr;
            g_0000000141D2F160[11].tSize.nSize = 1;
            g_0000000141D2F160[11].tSize.nCountSize = -1;
            g_0000000141D2F160[11].tSize.nCountOffset = -1;
            new (&g_0000000141D2F160[12]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000142060244);
        }
    }
    if (g_0000000142060240 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142060240);
        if (g_0000000142060240 == -1)
        {
            new (&g_0000000142060218) CarouselWidget_0000000140689550("CarouselWidget", (long long)sub_0000000140665A70("FocusableWidget"), g_0000000141D2F160);
            atexit(sub_00000001415B7160);
            crt::_Init_thread_footer(&g_0000000142060240);
        }
    }
    return (EnumType_000000014014D5A0*)&g_0000000142060218;
}

