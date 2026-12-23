#include <new>
// The NumericInputTextBoxWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_00000001417409E0[];   // 0x00000001417409E0

struct NumericInputTextBoxWidget_000000014068AB00 : EnumType_000000014014D5A0
{
    NumericInputTextBoxWidget_000000014068AB00(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_00000001417409E0;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B7180, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B7180();   // 0x00000001415B7180

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2F3D0[];   // 0x0000000141D2F3D0
extern void* g_0000000142060250;   // 0x0000000142060250
extern int g_000000014206024C;   // 0x000000014206024C
extern int g_0000000142060248;   // 0x0000000142060248

// 0x000000014068AB00
EnumType_000000014014D5A0* sub_000000014068AB00()
{
    if (g_000000014206024C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014206024C);
        if (g_000000014206024C == -1)
        {
            g_0000000141D2F3D0[0].nKind = 0;
            g_0000000141D2F3D0[0].nOffset = 0x12CC;
            g_0000000141D2F3D0[0].pType = nullptr;
            g_0000000141D2F3D0[0].tSize.nSize = 4;
            g_0000000141D2F3D0[0].tSize.nCountSize = -1;
            g_0000000141D2F3D0[0].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[1].szName = "maxValue";
            g_0000000141D2F3D0[1].nKind = 0;
            g_0000000141D2F3D0[1].nOffset = 0x12C8;
            g_0000000141D2F3D0[1].pType = nullptr;
            g_0000000141D2F3D0[1].tSize.nSize = 4;
            g_0000000141D2F3D0[1].tSize.nCountSize = -1;
            g_0000000141D2F3D0[1].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[2].szName = "scrollIncrement";
            g_0000000141D2F3D0[2].nKind = 0;
            g_0000000141D2F3D0[2].nOffset = 0x12D0;
            g_0000000141D2F3D0[2].pType = nullptr;
            g_0000000141D2F3D0[2].tSize.nSize = 4;
            g_0000000141D2F3D0[2].tSize.nCountSize = -1;
            g_0000000141D2F3D0[2].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[3].szName = "fastScrollIncrement";
            g_0000000141D2F3D0[3].nKind = 0;
            g_0000000141D2F3D0[3].nOffset = 0x12D4;
            g_0000000141D2F3D0[3].pType = nullptr;
            g_0000000141D2F3D0[3].tSize.nSize = 4;
            g_0000000141D2F3D0[3].tSize.nCountSize = -1;
            g_0000000141D2F3D0[3].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[4].szName = "fastScrollDelayMs";
            g_0000000141D2F3D0[4].nKind = 0;
            g_0000000141D2F3D0[4].nOffset = 0x12D8;
            g_0000000141D2F3D0[4].pType = nullptr;
            g_0000000141D2F3D0[4].tSize.nSize = 4;
            g_0000000141D2F3D0[4].tSize.nCountSize = -1;
            g_0000000141D2F3D0[4].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[5].szName = "fastestScrollIncrement";
            g_0000000141D2F3D0[5].nKind = 0;
            g_0000000141D2F3D0[5].nOffset = 0x12DC;
            g_0000000141D2F3D0[5].pType = nullptr;
            g_0000000141D2F3D0[5].tSize.nSize = 4;
            g_0000000141D2F3D0[5].tSize.nCountSize = -1;
            g_0000000141D2F3D0[5].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[6].szName = "fastestScrollDelayMs";
            g_0000000141D2F3D0[6].nKind = 0;
            g_0000000141D2F3D0[6].nOffset = 0x12E0;
            g_0000000141D2F3D0[6].pType = nullptr;
            g_0000000141D2F3D0[6].tSize.nSize = 4;
            g_0000000141D2F3D0[6].tSize.nCountSize = -1;
            g_0000000141D2F3D0[6].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[7].szName = "scrollUpButton";
            g_0000000141D2F3D0[7].nKind = 4;
            g_0000000141D2F3D0[7].nOffset = 0x1300;
            g_0000000141D2F3D0[7].pType = (const void*)sub_0000000140665A70("RepeatButtonWidget");
            g_0000000141D2F3D0[7].tSize.nSize = 0xA90;
            g_0000000141D2F3D0[7].tSize.nCountSize = -1;
            g_0000000141D2F3D0[7].tSize.nCountOffset = -1;
            g_0000000141D2F3D0[8].szName = "scrollDownButton";
            g_0000000141D2F3D0[8].nKind = 4;
            g_0000000141D2F3D0[8].nOffset = 0x1D90;
            g_0000000141D2F3D0[8].pType = (const void*)sub_0000000140665A70("RepeatButtonWidget");
            g_0000000141D2F3D0[8].tSize.nSize = 0xA90;
            g_0000000141D2F3D0[8].tSize.nCountSize = -1;
            g_0000000141D2F3D0[8].tSize.nCountOffset = -1;
            new (&g_0000000141D2F3D0[9]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014206024C);
        }
    }
    if (g_0000000142060248 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142060248);
        if (g_0000000142060248 == -1)
        {
            new (&g_0000000142060250) NumericInputTextBoxWidget_000000014068AB00("NumericInputTextBoxWidget", (long long)sub_0000000140665A70("InputTextBoxWidget"), g_0000000141D2F3D0);
            atexit(sub_00000001415B7180);
            crt::_Init_thread_footer(&g_0000000142060248);
        }
    }
    return (EnumType_000000014014D5A0*)&g_0000000142060250;
}

