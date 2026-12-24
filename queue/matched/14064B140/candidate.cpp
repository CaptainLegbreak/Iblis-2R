#include <new>
// The TableColumn UI type: built on first use from its name, its base type and its table of properties.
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
// the end. The type's destructor runs from the function handed to atexit, 0x0000000141529F00, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141529F00();   // 0x0000000141529F00

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C42BE0[];   // 0x0000000141C42BE0
// The type object, under the name its recorded destructor gives it.
struct Object_1405F5EB0
{
    void sub_00000001405F5EB0();   // 0x00000001405F5EB0
};
extern Object_1405F5EB0 g_0000000141F74E98;   // 0x0000000141F74E98
extern int g_0000000141F74E60;   // 0x0000000141F74E60
extern int g_0000000141F74E08;   // 0x0000000141F74E08

// 0x000000014064B140
void sub_000000014064B140()
{
    if (g_0000000141F74E60 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F74E60);
        if (g_0000000141F74E60 == -1)
        {
            g_0000000141C42BE0[0].nKind = 0;
            g_0000000141C42BE0[0].nOffset = 0;
            g_0000000141C42BE0[0].pType = nullptr;
            g_0000000141C42BE0[0].tSize.nSize = 4;
            g_0000000141C42BE0[0].tSize.nCountSize = -1;
            g_0000000141C42BE0[0].tSize.nCountOffset = -1;
            g_0000000141C42BE0[1].szName = "alignment";
            g_0000000141C42BE0[1].nKind = 4;
            g_0000000141C42BE0[1].nOffset = 4;
            g_0000000141C42BE0[1].pType = (const void*)sub_00000001405F6130("TableCellAlignment");
            g_0000000141C42BE0[1].tSize.nSize = 8;
            g_0000000141C42BE0[1].tSize.nCountSize = -1;
            g_0000000141C42BE0[1].tSize.nCountOffset = -1;
            new (&g_0000000141C42BE0[2]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F74E60);
        }
    }
    if (g_0000000141F74E08 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F74E08);
        if (g_0000000141F74E08 == -1)
        {
            new (&g_0000000141F74E98) EnumType_0000000140122310("TableColumn", 0, g_0000000141C42BE0);
            atexit(sub_0000000141529F00);
            crt::_Init_thread_footer(&g_0000000141F74E08);
        }
    }
}

