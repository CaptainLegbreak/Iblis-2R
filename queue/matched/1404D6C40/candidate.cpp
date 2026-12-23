#include <new>
// The SpriteColorTransform UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70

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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B3E00, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B3E00();   // 0x00000001415B3E00

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2B0F0[];   // 0x0000000141D2B0F0
// The type object, under the name its recorded destructor gives it.
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern Object_1406657F0 g_0000000141F95B90;   // 0x0000000141F95B90
extern int g_0000000141F95B04;   // 0x0000000141F95B04
extern int g_0000000141F95BE0;   // 0x0000000141F95BE0

// 0x00000001404D6C40
void sub_00000001404D6C40()
{
    if (g_0000000141F95B04 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F95B04);
        if (g_0000000141F95B04 == -1)
        {
            g_0000000141D2B0F0[0].nKind = 3;
            g_0000000141D2B0F0[0].nOffset = 0;
            g_0000000141D2B0F0[0].pType = nullptr;
            g_0000000141D2B0F0[0].tSize.nSize = 0x28;
            g_0000000141D2B0F0[0].tSize.nCountSize = -1;
            g_0000000141D2B0F0[0].tSize.nCountOffset = -1;
            g_0000000141D2B0F0[1].szName = "hsvTransform";
            g_0000000141D2B0F0[1].nKind = 4;
            g_0000000141D2B0F0[1].nOffset = 0x28;
            g_0000000141D2B0F0[1].pType = (const void*)sub_0000000140665A70("bcVec4");
            g_0000000141D2B0F0[1].tSize.nSize = 0x10;
            g_0000000141D2B0F0[1].tSize.nCountSize = -1;
            g_0000000141D2B0F0[1].tSize.nCountOffset = -1;
            g_0000000141D2B0F0[2].szName = "tintTransform";
            g_0000000141D2B0F0[2].nKind = 4;
            g_0000000141D2B0F0[2].nOffset = 0x38;
            g_0000000141D2B0F0[2].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D2B0F0[2].tSize.nSize = 0x10;
            g_0000000141D2B0F0[2].tSize.nCountSize = -1;
            g_0000000141D2B0F0[2].tSize.nCountOffset = -1;
            new (&g_0000000141D2B0F0[3]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F95B04);
        }
    }
    if (g_0000000141F95BE0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F95BE0);
        if (g_0000000141F95BE0 == -1)
        {
            new (&g_0000000141F95B90) EnumType_000000014014D5A0("SpriteColorTransform", 0, g_0000000141D2B0F0);
            atexit(sub_00000001415B3E00);
            crt::_Init_thread_footer(&g_0000000141F95BE0);
        }
    }
}

