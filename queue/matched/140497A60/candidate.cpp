#include <new>
// iblis: std:c++17
// The TutorialTooltipChildFormat type: built on first use from its name and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

struct TutorialTooltipChildFormat_0000000140497A60 : EnumType_0000000140122310
{
    TutorialTooltipChildFormat_0000000140497A60(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties) {}
    ~TutorialTooltipChildFormat_0000000140497A60() {}
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
// A property a layout file can set: where it is in the object and its type.
struct PropertySize_140497A60
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_140497A60
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_140497A60 tSize;           // 0x20
};


extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guards of two function-local statics, the table and the type, spelled out as the compiler writes them.
// The plain statics were tried and aren't equal: the compiler puts the table's leading constant rows in the image data, where
// the original stores them on the first call. With a helper that keeps those stores the bytes are still off, because the
// stores are scheduled in groups that start two instructions later than the original's. The footer stands in a namespace here,
// because under both plain names the compiler takes the block behind a guard for one that hardly ever runs and moves it to
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141525B30, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141525B30();   // 0x0000000141525B30

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_140497A60 AlignedProperty;
extern AlignedProperty g_0000000141C3C920[];   // 0x0000000141C3C920
// The type object, under the name its recorded destructor gives it.
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Object_1405F5EB0 g_0000000141EA6EF0;   // 0x0000000141EA6EF0
extern int g_0000000141EA6F4C;   // 0x0000000141EA6F4C
extern int g_0000000141EA6F18;   // 0x0000000141EA6F18

// 0x0000000140497A60
void sub_0000000140497A60()
{
    if (g_0000000141EA6F4C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA6F4C);
        if (g_0000000141EA6F4C == -1)
        {
            g_0000000141C3C920[0].nKind = 3;
            g_0000000141C3C920[0].nOffset = 0;
            g_0000000141C3C920[0].pType = nullptr;
            g_0000000141C3C920[0].tSize.nSize = 0x28;
            g_0000000141C3C920[0].tSize.nCountSize = -1;
            g_0000000141C3C920[0].tSize.nCountOffset = -1;
            g_0000000141C3C920[1].szName = "titleRect";
            g_0000000141C3C920[1].nKind = 4;
            g_0000000141C3C920[1].nOffset = 0x28;
            g_0000000141C3C920[1].pType = sub_00000001405F6130("IntPoint");
            g_0000000141C3C920[1].tSize.nSize = 0x8;
            g_0000000141C3C920[1].tSize.nCountSize = -1;
            g_0000000141C3C920[1].tSize.nCountOffset = -1;
            g_0000000141C3C920[2].szName = "titleText";
            g_0000000141C3C920[2].nKind = 3;
            g_0000000141C3C920[2].nOffset = 0x30;
            g_0000000141C3C920[2].pType = nullptr;
            g_0000000141C3C920[2].tSize.nSize = 0x28;
            g_0000000141C3C920[2].tSize.nCountSize = -1;
            g_0000000141C3C920[2].tSize.nCountOffset = -1;
            g_0000000141C3C920[3].szName = "textRect";
            g_0000000141C3C920[3].nKind = 4;
            g_0000000141C3C920[3].nOffset = 0x58;
            g_0000000141C3C920[3].pType = sub_00000001405F6130("IntRect");
            g_0000000141C3C920[3].tSize.nSize = 0x10;
            g_0000000141C3C920[3].tSize.nCountSize = -1;
            g_0000000141C3C920[3].tSize.nCountOffset = -1;
            g_0000000141C3C920[4].szName = "text";
            g_0000000141C3C920[4].nKind = 3;
            g_0000000141C3C920[4].nOffset = 0x68;
            g_0000000141C3C920[4].pType = nullptr;
            g_0000000141C3C920[4].tSize.nSize = 0x28;
            g_0000000141C3C920[4].tSize.nCountSize = -1;
            g_0000000141C3C920[4].tSize.nCountOffset = -1;
            g_0000000141C3C920[5].szName = "confirmRect";
            g_0000000141C3C920[5].nKind = 4;
            g_0000000141C3C920[5].nOffset = 0x90;
            g_0000000141C3C920[5].pType = sub_00000001405F6130("IntPoint");
            g_0000000141C3C920[5].tSize.nSize = 0x8;
            g_0000000141C3C920[5].tSize.nCountSize = -1;
            g_0000000141C3C920[5].tSize.nCountOffset = -1;
            g_0000000141C3C920[6].szName = "dismissRect";
            g_0000000141C3C920[6].nKind = 4;
            g_0000000141C3C920[6].nOffset = 0x98;
            g_0000000141C3C920[6].pType = sub_00000001405F6130("IntPoint");
            g_0000000141C3C920[6].tSize.nSize = 0x8;
            g_0000000141C3C920[6].tSize.nCountSize = -1;
            g_0000000141C3C920[6].tSize.nCountOffset = -1;
            g_0000000141C3C920[7].szName = "highlightRect";
            g_0000000141C3C920[7].nKind = 4;
            g_0000000141C3C920[7].nOffset = 0xA0;
            g_0000000141C3C920[7].pType = sub_00000001405F6130("IntRect");
            g_0000000141C3C920[7].tSize.nSize = 0x10;
            g_0000000141C3C920[7].tSize.nCountSize = -1;
            g_0000000141C3C920[7].tSize.nCountOffset = -1;
            g_0000000141C3C920[8].szName = "tooltipAnchor";
            g_0000000141C3C920[8].nKind = 4;
            g_0000000141C3C920[8].nOffset = 0xB0;
            g_0000000141C3C920[8].pType = sub_00000001405F6130("FloatPoint");
            g_0000000141C3C920[8].tSize.nSize = 0x8;
            g_0000000141C3C920[8].tSize.nCountSize = -1;
            g_0000000141C3C920[8].tSize.nCountOffset = -1;
            new (&g_0000000141C3C920[9]) Property_140497A60{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141EA6F4C);
        }
    }
    if (g_0000000141EA6F18 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA6F18);
        if (g_0000000141EA6F18 == -1)
        {
            new (&g_0000000141EA6EF0) TutorialTooltipChildFormat_0000000140497A60("TutorialTooltipChildFormat", 0, g_0000000141C3C920);
            atexit(sub_0000000141525B30);
            crt::_Init_thread_footer(&g_0000000141EA6F18);
        }
    }
}

