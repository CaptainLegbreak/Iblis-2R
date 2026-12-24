#include <new>
// The SpriteColorTransformOverride UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130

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
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141525690, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141525690();   // 0x0000000141525690

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3C200[];   // 0x0000000141C3C200
// The type object, under the name its recorded destructor gives it.
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Object_1405F5EB0 g_0000000141EA67A8;   // 0x0000000141EA67A8
extern int g_0000000141EA6700;   // 0x0000000141EA6700
extern int g_0000000141EA66F0;   // 0x0000000141EA66F0

// 0x000000014048A6C0
void sub_000000014048A6C0()
{
    if (g_0000000141EA6700 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA6700);
        if (g_0000000141EA6700 == -1)
        {
            g_0000000141C3C200[0].nKind = 3;
            g_0000000141C3C200[0].nOffset = 0;
            g_0000000141C3C200[0].pType = nullptr;
            g_0000000141C3C200[0].tSize.nSize = 0x28;
            g_0000000141C3C200[0].tSize.nCountSize = -1;
            g_0000000141C3C200[0].tSize.nCountOffset = -1;
            g_0000000141C3C200[1].szName = "legacyTransform";
            g_0000000141C3C200[1].nKind = 5;
            g_0000000141C3C200[1].nOffset = 0x28;
            g_0000000141C3C200[1].pType = (const void*)sub_00000001405F6130("EITRANSFORM");
            g_0000000141C3C200[1].tSize.nSize = 4;
            g_0000000141C3C200[1].tSize.nCountSize = -1;
            g_0000000141C3C200[1].tSize.nCountOffset = -1;
            g_0000000141C3C200[2].szName = "targetTransform";
            g_0000000141C3C200[2].nKind = 4;
            g_0000000141C3C200[2].nOffset = 0x30;
            g_0000000141C3C200[2].pType = (const void*)sub_00000001405F6130("SpriteColorTransform");
            g_0000000141C3C200[2].tSize.nSize = 0x48;
            g_0000000141C3C200[2].tSize.nCountSize = -1;
            g_0000000141C3C200[2].tSize.nCountOffset = -1;
            new (&g_0000000141C3C200[3]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141EA6700);
        }
    }
    if (g_0000000141EA66F0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA66F0);
        if (g_0000000141EA66F0 == -1)
        {
            new (&g_0000000141EA67A8) EnumType_0000000140122310("SpriteColorTransformOverride", 0, g_0000000141C3C200);
            atexit(sub_0000000141525690);
            crt::_Init_thread_footer(&g_0000000141EA66F0);
        }
    }
}

