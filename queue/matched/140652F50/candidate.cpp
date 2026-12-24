#include <new>
// The PresenceImageWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_00000001416596B0[];   // 0x00000001416596B0

struct PresenceImageWidget_0000000140652F50 : EnumType_0000000140122310
{
    PresenceImageWidget_0000000140652F50(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_00000001416596B0;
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
// the end. The type's destructor runs from the function handed to atexit, 0x000000014152A0F0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014152A0F0();   // 0x000000014152A0F0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C43390[];   // 0x0000000141C43390
extern void* g_0000000141F75088;   // 0x0000000141F75088
extern int g_0000000141F750B4;   // 0x0000000141F750B4
extern int g_0000000141F750B0;   // 0x0000000141F750B0

// 0x0000000140652F50
EnumType_0000000140122310* sub_0000000140652F50()
{
    if (g_0000000141F750B4 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F750B4);
        if (g_0000000141F750B4 == -1)
        {
            g_0000000141C43390[0].nKind = 2;
            g_0000000141C43390[0].nOffset = 0x8C;
            g_0000000141C43390[0].pType = nullptr;
            g_0000000141C43390[0].tSize.nSize = 4;
            g_0000000141C43390[0].tSize.nCountSize = -1;
            g_0000000141C43390[0].tSize.nCountOffset = -1;
            g_0000000141C43390[1].szName = "blendMode";
            g_0000000141C43390[1].nKind = 5;
            g_0000000141C43390[1].nOffset = 0x90;
            g_0000000141C43390[1].pType = (const void*)sub_00000001405F6130("SpriteBlendMode");
            g_0000000141C43390[1].tSize.nSize = 4;
            g_0000000141C43390[1].tSize.nCountSize = -1;
            g_0000000141C43390[1].tSize.nCountOffset = -1;
            g_0000000141C43390[2].szName = "tint";
            g_0000000141C43390[2].nKind = 4;
            g_0000000141C43390[2].nOffset = 0x94;
            g_0000000141C43390[2].pType = (const void*)sub_00000001405F6130("Color");
            g_0000000141C43390[2].tSize.nSize = 0x10;
            g_0000000141C43390[2].tSize.nCountSize = -1;
            g_0000000141C43390[2].tSize.nCountOffset = -1;
            g_0000000141C43390[3].szName = "useSDLegacyOrigin";
            g_0000000141C43390[3].nKind = 1;
            g_0000000141C43390[3].nOffset = 0xB4;
            g_0000000141C43390[3].pType = nullptr;
            g_0000000141C43390[3].tSize.nSize = 1;
            g_0000000141C43390[3].tSize.nCountSize = -1;
            g_0000000141C43390[3].tSize.nCountOffset = -1;
            g_0000000141C43390[4].szName = "useAdvancedColoring";
            g_0000000141C43390[4].nKind = 1;
            g_0000000141C43390[4].nOffset = 0xB5;
            g_0000000141C43390[4].pType = nullptr;
            g_0000000141C43390[4].tSize.nSize = 1;
            g_0000000141C43390[4].tSize.nCountSize = -1;
            g_0000000141C43390[4].tSize.nCountOffset = -1;
            g_0000000141C43390[5].szName = "isLinear";
            g_0000000141C43390[5].nKind = 1;
            g_0000000141C43390[5].nOffset = 0xB6;
            g_0000000141C43390[5].pType = nullptr;
            g_0000000141C43390[5].tSize.nSize = 1;
            g_0000000141C43390[5].tSize.nCountSize = -1;
            g_0000000141C43390[5].tSize.nCountOffset = -1;
            g_0000000141C43390[6].szName = "skipScaling";
            g_0000000141C43390[6].nKind = 1;
            g_0000000141C43390[6].nOffset = 0xB7;
            g_0000000141C43390[6].pType = nullptr;
            g_0000000141C43390[6].tSize.nSize = 1;
            g_0000000141C43390[6].tSize.nCountSize = -1;
            g_0000000141C43390[6].tSize.nCountOffset = -1;
            g_0000000141C43390[7].szName = "recolorRange";
            g_0000000141C43390[7].nKind = 4;
            g_0000000141C43390[7].nOffset = 0xB8;
            g_0000000141C43390[7].pType = (const void*)sub_00000001405F6130("SpriteColorRange");
            g_0000000141C43390[7].tSize.nSize = 0x18;
            g_0000000141C43390[7].tSize.nCountSize = -1;
            g_0000000141C43390[7].tSize.nCountOffset = -1;
            g_0000000141C43390[8].szName = "hsvTransform";
            g_0000000141C43390[8].nKind = 4;
            g_0000000141C43390[8].nOffset = 0xD0;
            g_0000000141C43390[8].pType = (const void*)sub_00000001405F6130("bcVec4");
            g_0000000141C43390[8].tSize.nSize = 0x10;
            g_0000000141C43390[8].tSize.nCountSize = -1;
            g_0000000141C43390[8].tSize.nCountOffset = -1;
            new (&g_0000000141C43390[9]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F750B4);
        }
    }
    if (g_0000000141F750B0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F750B0);
        if (g_0000000141F750B0 == -1)
        {
            new (&g_0000000141F75088) PresenceImageWidget_0000000140652F50("PresenceImageWidget", (long long)sub_00000001405F6130("Widget"), g_0000000141C43390);
            atexit(sub_000000014152A0F0);
            crt::_Init_thread_footer(&g_0000000141F750B0);
        }
    }
    return (EnumType_0000000140122310*)&g_0000000141F75088;
}

