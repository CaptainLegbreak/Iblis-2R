#include <new>
// iblis: std:c++17
// The TutorialTooltipChildFormat type: built on first use from its name and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

struct TutorialTooltipChildFormat_00000001404E4190 : EnumType_000000014014D5A0
{
    TutorialTooltipChildFormat_00000001404E4190(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties) {}
    ~TutorialTooltipChildFormat_00000001404E4190() {}
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1404E4190
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1404E4190
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1404E4190 tSize;           // 0x20
};


extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guards of two function-local statics, the table and the type, spelled out as the compiler writes them.
// The plain statics were tried and aren't equal: the compiler puts the table's leading constant rows in the image data, where
// the original stores them on the first call. With a helper that keeps those stores the bytes are still off, because the
// stores are scheduled in groups that start two instructions later than the original's. The footer stands in a namespace here,
// because under both plain names the compiler takes the block behind a guard for one that hardly ever runs and moves it to
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B42B0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B42B0();   // 0x00000001415B42B0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1404E4190 AlignedProperty;
extern AlignedProperty g_0000000141D2BB40[];   // 0x0000000141D2BB40
// The type object, under the name its recorded destructor gives it.
struct Object_1406657F0
{
    void sub_00000001406657F0();   // 0x00000001406657F0
};
extern Object_1406657F0 g_0000000141F96300;   // 0x0000000141F96300
extern int g_0000000141F9635C;   // 0x0000000141F9635C
extern int g_0000000141F96328;   // 0x0000000141F96328

// 0x00000001404E4190
void sub_00000001404E4190()
{
    if (g_0000000141F9635C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F9635C);
        if (g_0000000141F9635C == -1)
        {
            g_0000000141D2BB40[0].nKind = 3;
            g_0000000141D2BB40[0].nOffset = 0;
            g_0000000141D2BB40[0].pType = nullptr;
            g_0000000141D2BB40[0].tSize.nSize = 0x28;
            g_0000000141D2BB40[0].tSize.nCountSize = -1;
            g_0000000141D2BB40[0].tSize.nCountOffset = -1;
            g_0000000141D2BB40[1].szName = "titleRect";
            g_0000000141D2BB40[1].nKind = 4;
            g_0000000141D2BB40[1].nOffset = 0x28;
            g_0000000141D2BB40[1].pType = sub_0000000140665A70("IntPoint");
            g_0000000141D2BB40[1].tSize.nSize = 0x8;
            g_0000000141D2BB40[1].tSize.nCountSize = -1;
            g_0000000141D2BB40[1].tSize.nCountOffset = -1;
            g_0000000141D2BB40[2].szName = "titleText";
            g_0000000141D2BB40[2].nKind = 3;
            g_0000000141D2BB40[2].nOffset = 0x30;
            g_0000000141D2BB40[2].pType = nullptr;
            g_0000000141D2BB40[2].tSize.nSize = 0x28;
            g_0000000141D2BB40[2].tSize.nCountSize = -1;
            g_0000000141D2BB40[2].tSize.nCountOffset = -1;
            g_0000000141D2BB40[3].szName = "textRect";
            g_0000000141D2BB40[3].nKind = 4;
            g_0000000141D2BB40[3].nOffset = 0x58;
            g_0000000141D2BB40[3].pType = sub_0000000140665A70("IntRect");
            g_0000000141D2BB40[3].tSize.nSize = 0x10;
            g_0000000141D2BB40[3].tSize.nCountSize = -1;
            g_0000000141D2BB40[3].tSize.nCountOffset = -1;
            g_0000000141D2BB40[4].szName = "text";
            g_0000000141D2BB40[4].nKind = 3;
            g_0000000141D2BB40[4].nOffset = 0x68;
            g_0000000141D2BB40[4].pType = nullptr;
            g_0000000141D2BB40[4].tSize.nSize = 0x28;
            g_0000000141D2BB40[4].tSize.nCountSize = -1;
            g_0000000141D2BB40[4].tSize.nCountOffset = -1;
            g_0000000141D2BB40[5].szName = "confirmRect";
            g_0000000141D2BB40[5].nKind = 4;
            g_0000000141D2BB40[5].nOffset = 0x90;
            g_0000000141D2BB40[5].pType = sub_0000000140665A70("IntPoint");
            g_0000000141D2BB40[5].tSize.nSize = 0x8;
            g_0000000141D2BB40[5].tSize.nCountSize = -1;
            g_0000000141D2BB40[5].tSize.nCountOffset = -1;
            g_0000000141D2BB40[6].szName = "dismissRect";
            g_0000000141D2BB40[6].nKind = 4;
            g_0000000141D2BB40[6].nOffset = 0x98;
            g_0000000141D2BB40[6].pType = sub_0000000140665A70("IntPoint");
            g_0000000141D2BB40[6].tSize.nSize = 0x8;
            g_0000000141D2BB40[6].tSize.nCountSize = -1;
            g_0000000141D2BB40[6].tSize.nCountOffset = -1;
            g_0000000141D2BB40[7].szName = "highlightRect";
            g_0000000141D2BB40[7].nKind = 4;
            g_0000000141D2BB40[7].nOffset = 0xA0;
            g_0000000141D2BB40[7].pType = sub_0000000140665A70("IntRect");
            g_0000000141D2BB40[7].tSize.nSize = 0x10;
            g_0000000141D2BB40[7].tSize.nCountSize = -1;
            g_0000000141D2BB40[7].tSize.nCountOffset = -1;
            g_0000000141D2BB40[8].szName = "tooltipAnchor";
            g_0000000141D2BB40[8].nKind = 4;
            g_0000000141D2BB40[8].nOffset = 0xB0;
            g_0000000141D2BB40[8].pType = sub_0000000140665A70("FloatPoint");
            g_0000000141D2BB40[8].tSize.nSize = 0x8;
            g_0000000141D2BB40[8].tSize.nCountSize = -1;
            g_0000000141D2BB40[8].tSize.nCountOffset = -1;
            new (&g_0000000141D2BB40[9]) Property_1404E4190{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F9635C);
        }
    }
    if (g_0000000141F96328 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F96328);
        if (g_0000000141F96328 == -1)
        {
            new (&g_0000000141F96300) TutorialTooltipChildFormat_00000001404E4190("TutorialTooltipChildFormat", 0, g_0000000141D2BB40);
            atexit(sub_00000001415B42B0);
            crt::_Init_thread_footer(&g_0000000141F96328);
        }
    }
}

