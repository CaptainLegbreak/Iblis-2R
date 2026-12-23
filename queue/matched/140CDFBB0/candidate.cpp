#include <new>
// The HelpPanelChildFormat UI type: built on first use from its name, its base type and its table of properties.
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415D57D0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415D57D0();   // 0x00000001415D57D0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D35720[];   // 0x0000000141D35720
// The type object, under the name its recorded destructor gives it.
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern Object_1406657F0 g_000000014261ADF0;   // 0x000000014261ADF0
extern int g_000000014261ADEC;   // 0x000000014261ADEC
extern int g_000000014261AE18;   // 0x000000014261AE18

// 0x0000000140CDFBB0
void sub_0000000140CDFBB0()
{
    if (g_000000014261ADEC > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014261ADEC);
        if (g_000000014261ADEC == -1)
        {
            g_0000000141D35720[0].nKind = 3;
            g_0000000141D35720[0].nOffset = 0;
            g_0000000141D35720[0].pType = nullptr;
            g_0000000141D35720[0].tSize.nSize = 0x28;
            g_0000000141D35720[0].tSize.nCountSize = -1;
            g_0000000141D35720[0].tSize.nCountOffset = -1;
            g_0000000141D35720[1].szName = "rect";
            g_0000000141D35720[1].nKind = 4;
            g_0000000141D35720[1].nOffset = 0x28;
            g_0000000141D35720[1].pType = (const void*)sub_0000000140665A70("IntRect");
            g_0000000141D35720[1].tSize.nSize = 0x10;
            g_0000000141D35720[1].tSize.nCountSize = -1;
            g_0000000141D35720[1].tSize.nCountOffset = -1;
            g_0000000141D35720[2].szName = "command";
            g_0000000141D35720[2].nKind = 5;
            g_0000000141D35720[2].nOffset = 0x3C;
            g_0000000141D35720[2].pType = (const void*)sub_0000000140665A70("ECMD");
            g_0000000141D35720[2].tSize.nSize = 4;
            g_0000000141D35720[2].tSize.nCountSize = 0x10;
            g_0000000141D35720[2].tSize.nCountOffset = 0x38;
            g_0000000141D35720[3].szName = "visible";
            g_0000000141D35720[3].nKind = 1;
            g_0000000141D35720[3].nOffset = 0x7C;
            g_0000000141D35720[3].pType = nullptr;
            g_0000000141D35720[3].tSize.nSize = 1;
            g_0000000141D35720[3].tSize.nCountSize = -1;
            g_0000000141D35720[3].tSize.nCountOffset = -1;
            g_0000000141D35720[4].szName = "text";
            g_0000000141D35720[4].nKind = 3;
            g_0000000141D35720[4].nOffset = 0x80;
            g_0000000141D35720[4].pType = nullptr;
            g_0000000141D35720[4].tSize.nSize = 0x28;
            g_0000000141D35720[4].tSize.nCountSize = -1;
            g_0000000141D35720[4].tSize.nCountOffset = -1;
            new (&g_0000000141D35720[5]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014261ADEC);
        }
    }
    if (g_000000014261AE18 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014261AE18);
        if (g_000000014261AE18 == -1)
        {
            new (&g_000000014261ADF0) EnumType_000000014014D5A0("HelpPanelChildFormat", 0, g_0000000141D35720);
            atexit(sub_00000001415D57D0);
            crt::_Init_thread_footer(&g_000000014261AE18);
        }
    }
}

