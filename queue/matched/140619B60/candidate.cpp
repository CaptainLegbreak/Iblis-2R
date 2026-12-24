#include <new>
// The CarouselWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141653B90[];   // 0x0000000141653B90

struct CarouselWidget_0000000140619B60 : WidgetType
{
    CarouselWidget_0000000140619B60(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141653B90;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415289E0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_00000001415289E0();   // 0x00000001415289E0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3FF40[];   // 0x0000000141C3FF40
extern void* g_0000000141F70E08;   // 0x0000000141F70E08
extern int g_0000000141F70E34;   // 0x0000000141F70E34
extern int g_0000000141F70E30;   // 0x0000000141F70E30

// 0x0000000140619B60
WidgetType* sub_0000000140619B60()
{
    if (g_0000000141F70E34 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70E34);
        if (g_0000000141F70E34 == -1)
        {
            g_0000000141C3FF40[0].nKind = 3;
            g_0000000141C3FF40[0].nOffset = 0x558;
            g_0000000141C3FF40[0].pType = nullptr;
            g_0000000141C3FF40[0].tSize.nSize = 0x28;
            g_0000000141C3FF40[0].tSize.nCountSize = 0x10;
            g_0000000141C3FF40[0].tSize.nCountOffset = 0x7E8;
            g_0000000141C3FF40[1].szName = "textClickedChangesState";
            g_0000000141C3FF40[1].nKind = 1;
            g_0000000141C3FF40[1].nOffset = 0x7F0;
            g_0000000141C3FF40[1].pType = nullptr;
            g_0000000141C3FF40[1].tSize.nSize = 1;
            g_0000000141C3FF40[1].tSize.nCountSize = -1;
            g_0000000141C3FF40[1].tSize.nCountOffset = -1;
            g_0000000141C3FF40[2].szName = "fontType";
            g_0000000141C3FF40[2].nKind = 5;
            g_0000000141C3FF40[2].nOffset = 0x8A0;
            g_0000000141C3FF40[2].pType = (const void*)sub_00000001405F6130("EFONTTYPE");
            g_0000000141C3FF40[2].tSize.nSize = 4;
            g_0000000141C3FF40[2].tSize.nCountSize = -1;
            g_0000000141C3FF40[2].tSize.nCountOffset = -1;
            g_0000000141C3FF40[3].szName = "onUpdateMessage";
            g_0000000141C3FF40[3].nKind = 6;
            g_0000000141C3FF40[3].nOffset = 0x8A8;
            g_0000000141C3FF40[3].pType = nullptr;
            g_0000000141C3FF40[3].tSize.nSize = 0x20;
            g_0000000141C3FF40[3].tSize.nCountSize = -1;
            g_0000000141C3FF40[3].tSize.nCountOffset = -1;
            g_0000000141C3FF40[4].szName = "leftBracketFilepath";
            g_0000000141C3FF40[4].nKind = 3;
            g_0000000141C3FF40[4].nOffset = 0x8D8;
            g_0000000141C3FF40[4].pType = nullptr;
            g_0000000141C3FF40[4].tSize.nSize = 0x28;
            g_0000000141C3FF40[4].tSize.nCountSize = -1;
            g_0000000141C3FF40[4].tSize.nCountOffset = -1;
            g_0000000141C3FF40[5].szName = "rightBracketFilepath";
            g_0000000141C3FF40[5].nKind = 3;
            g_0000000141C3FF40[5].nOffset = 0x900;
            g_0000000141C3FF40[5].pType = nullptr;
            g_0000000141C3FF40[5].tSize.nSize = 0x28;
            g_0000000141C3FF40[5].tSize.nCountSize = -1;
            g_0000000141C3FF40[5].tSize.nCountOffset = -1;
            g_0000000141C3FF40[6].szName = "disabledColor";
            g_0000000141C3FF40[6].nKind = 4;
            g_0000000141C3FF40[6].nOffset = 0x928;
            g_0000000141C3FF40[6].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3FF40[6].tSize.nSize = 0x10;
            g_0000000141C3FF40[6].tSize.nCountSize = -1;
            g_0000000141C3FF40[6].tSize.nCountOffset = -1;
            g_0000000141C3FF40[7].szName = "enabledColor";
            g_0000000141C3FF40[7].nKind = 4;
            g_0000000141C3FF40[7].nOffset = 0x938;
            g_0000000141C3FF40[7].pType = (const void*)sub_00000001405F6130("D2WinFontColor");
            g_0000000141C3FF40[7].tSize.nSize = 0x10;
            g_0000000141C3FF40[7].tSize.nCountSize = -1;
            g_0000000141C3FF40[7].tSize.nCountOffset = -1;
            g_0000000141C3FF40[8].szName = "style";
            g_0000000141C3FF40[8].nKind = 4;
            g_0000000141C3FF40[8].nOffset = 0x800;
            g_0000000141C3FF40[8].pType = (const void*)sub_00000001405F6130("D2WinFontStyle");
            g_0000000141C3FF40[8].tSize.nSize = 0xA0;
            g_0000000141C3FF40[8].tSize.nCountSize = -1;
            g_0000000141C3FF40[8].tSize.nCountOffset = -1;
            g_0000000141C3FF40[9].szName = "sound";
            g_0000000141C3FF40[9].nKind = 3;
            g_0000000141C3FF40[9].nOffset = 0x948;
            g_0000000141C3FF40[9].pType = nullptr;
            g_0000000141C3FF40[9].tSize.nSize = 0x28;
            g_0000000141C3FF40[9].tSize.nCountSize = -1;
            g_0000000141C3FF40[9].tSize.nCountOffset = -1;
            g_0000000141C3FF40[10].szName = "wrapAround";
            g_0000000141C3FF40[10].nKind = 1;
            g_0000000141C3FF40[10].nOffset = 0x970;
            g_0000000141C3FF40[10].pType = nullptr;
            g_0000000141C3FF40[10].tSize.nSize = 1;
            g_0000000141C3FF40[10].tSize.nCountSize = -1;
            g_0000000141C3FF40[10].tSize.nCountOffset = -1;
            g_0000000141C3FF40[11].szName = "gapList";
            g_0000000141C3FF40[11].nKind = 1;
            g_0000000141C3FF40[11].nOffset = 0x971;
            g_0000000141C3FF40[11].pType = nullptr;
            g_0000000141C3FF40[11].tSize.nSize = 1;
            g_0000000141C3FF40[11].tSize.nCountSize = -1;
            g_0000000141C3FF40[11].tSize.nCountOffset = -1;
            new (&g_0000000141C3FF40[12]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F70E34);
        }
    }
    if (g_0000000141F70E30 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70E30);
        if (g_0000000141F70E30 == -1)
        {
            new (&g_0000000141F70E08) CarouselWidget_0000000140619B60("CarouselWidget", (long long)sub_00000001405F6130("FocusableWidget"), g_0000000141C3FF40);
            atexit(sub_00000001415289E0);
            crt::_Init_thread_footer(&g_0000000141F70E30);
        }
    }
    return (WidgetType*)&g_0000000141F70E08;
}

