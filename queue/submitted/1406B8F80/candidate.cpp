#include <new>
// The ThreeStateButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_0000000141745400[];   // 0x0000000141745400

struct ThreeStateButtonWidget_00000001406B8F80 : EnumType_000000014014D5A0
{
    ThreeStateButtonWidget_00000001406B8F80(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141745400;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B8600, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B8600();   // 0x00000001415B8600

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D31770[];   // 0x0000000141D31770
extern void* g_0000000142064320;   // 0x0000000142064320
extern int g_000000014206434C;   // 0x000000014206434C
extern int g_0000000142064348;   // 0x0000000142064348

// 0x00000001406B8F80
EnumType_000000014014D5A0* sub_00000001406B8F80()
{
    if (g_000000014206434C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014206434C);
        if (g_000000014206434C == -1)
        {
            g_0000000141D31770[0].nKind = 0;
            g_0000000141D31770[0].nOffset = 0xA88;
            g_0000000141D31770[0].pType = nullptr;
            g_0000000141D31770[0].tSize.nSize = 4;
            g_0000000141D31770[0].tSize.nCountSize = -1;
            g_0000000141D31770[0].tSize.nCountOffset = -1;
            g_0000000141D31770[1].szName = "state0Frame";
            g_0000000141D31770[1].nKind = 0;
            g_0000000141D31770[1].nOffset = 0xA8C;
            g_0000000141D31770[1].pType = nullptr;
            g_0000000141D31770[1].tSize.nSize = 4;
            g_0000000141D31770[1].tSize.nCountSize = -1;
            g_0000000141D31770[1].tSize.nCountOffset = -1;
            g_0000000141D31770[2].szName = "state0PressedFrame";
            g_0000000141D31770[2].nKind = 0;
            g_0000000141D31770[2].nOffset = 0xA90;
            g_0000000141D31770[2].pType = nullptr;
            g_0000000141D31770[2].tSize.nSize = 4;
            g_0000000141D31770[2].tSize.nCountSize = -1;
            g_0000000141D31770[2].tSize.nCountOffset = -1;
            g_0000000141D31770[3].szName = "state0HoveredFrame";
            g_0000000141D31770[3].nKind = 0;
            g_0000000141D31770[3].nOffset = 0xA94;
            g_0000000141D31770[3].pType = nullptr;
            g_0000000141D31770[3].tSize.nSize = 4;
            g_0000000141D31770[3].tSize.nCountSize = -1;
            g_0000000141D31770[3].tSize.nCountOffset = -1;
            g_0000000141D31770[4].szName = "state0DisabledFrame";
            g_0000000141D31770[4].nKind = 0;
            g_0000000141D31770[4].nOffset = 0xA98;
            g_0000000141D31770[4].pType = nullptr;
            g_0000000141D31770[4].tSize.nSize = 4;
            g_0000000141D31770[4].tSize.nCountSize = -1;
            g_0000000141D31770[4].tSize.nCountOffset = -1;
            g_0000000141D31770[5].szName = "state1Frame";
            g_0000000141D31770[5].nKind = 0;
            g_0000000141D31770[5].nOffset = 0xA9C;
            g_0000000141D31770[5].pType = nullptr;
            g_0000000141D31770[5].tSize.nSize = 4;
            g_0000000141D31770[5].tSize.nCountSize = -1;
            g_0000000141D31770[5].tSize.nCountOffset = -1;
            g_0000000141D31770[6].szName = "state1PressedFrame";
            g_0000000141D31770[6].nKind = 0;
            g_0000000141D31770[6].nOffset = 0xAA0;
            g_0000000141D31770[6].pType = nullptr;
            g_0000000141D31770[6].tSize.nSize = 4;
            g_0000000141D31770[6].tSize.nCountSize = -1;
            g_0000000141D31770[6].tSize.nCountOffset = -1;
            g_0000000141D31770[7].szName = "state1HoveredFrame";
            g_0000000141D31770[7].nKind = 0;
            g_0000000141D31770[7].nOffset = 0xAA4;
            g_0000000141D31770[7].pType = nullptr;
            g_0000000141D31770[7].tSize.nSize = 4;
            g_0000000141D31770[7].tSize.nCountSize = -1;
            g_0000000141D31770[7].tSize.nCountOffset = -1;
            g_0000000141D31770[8].szName = "state1DisabledFrame";
            g_0000000141D31770[8].nKind = 0;
            g_0000000141D31770[8].nOffset = 0xAA8;
            g_0000000141D31770[8].pType = nullptr;
            g_0000000141D31770[8].tSize.nSize = 4;
            g_0000000141D31770[8].tSize.nCountSize = -1;
            g_0000000141D31770[8].tSize.nCountOffset = -1;
            g_0000000141D31770[9].szName = "state2Frame";
            g_0000000141D31770[9].nKind = 0;
            g_0000000141D31770[9].nOffset = 0xAAC;
            g_0000000141D31770[9].pType = nullptr;
            g_0000000141D31770[9].tSize.nSize = 4;
            g_0000000141D31770[9].tSize.nCountSize = -1;
            g_0000000141D31770[9].tSize.nCountOffset = -1;
            g_0000000141D31770[10].szName = "state2PressedFrame";
            g_0000000141D31770[10].nKind = 0;
            g_0000000141D31770[10].nOffset = 0xAB0;
            g_0000000141D31770[10].pType = nullptr;
            g_0000000141D31770[10].tSize.nSize = 4;
            g_0000000141D31770[10].tSize.nCountSize = -1;
            g_0000000141D31770[10].tSize.nCountOffset = -1;
            g_0000000141D31770[11].szName = "state2HoveredFrame";
            g_0000000141D31770[11].nKind = 0;
            g_0000000141D31770[11].nOffset = 0xAB4;
            g_0000000141D31770[11].pType = nullptr;
            g_0000000141D31770[11].tSize.nSize = 4;
            g_0000000141D31770[11].tSize.nCountSize = -1;
            g_0000000141D31770[11].tSize.nCountOffset = -1;
            g_0000000141D31770[12].szName = "state2DisabledFrame";
            g_0000000141D31770[12].nKind = 0;
            g_0000000141D31770[12].nOffset = 0xAB8;
            g_0000000141D31770[12].pType = nullptr;
            g_0000000141D31770[12].tSize.nSize = 4;
            g_0000000141D31770[12].tSize.nCountSize = -1;
            g_0000000141D31770[12].tSize.nCountOffset = -1;
            g_0000000141D31770[13].szName = "state0TooltipString";
            g_0000000141D31770[13].nKind = 3;
            g_0000000141D31770[13].nOffset = 0xAC0;
            g_0000000141D31770[13].pType = nullptr;
            g_0000000141D31770[13].tSize.nSize = 0x28;
            g_0000000141D31770[13].tSize.nCountSize = -1;
            g_0000000141D31770[13].tSize.nCountOffset = -1;
            g_0000000141D31770[14].szName = "state1TooltipString";
            g_0000000141D31770[14].nKind = 3;
            g_0000000141D31770[14].nOffset = 0xAE8;
            g_0000000141D31770[14].pType = nullptr;
            g_0000000141D31770[14].tSize.nSize = 0x28;
            g_0000000141D31770[14].tSize.nCountSize = -1;
            g_0000000141D31770[14].tSize.nCountOffset = -1;
            g_0000000141D31770[15].szName = "state2TooltipString";
            g_0000000141D31770[15].nKind = 3;
            g_0000000141D31770[15].nOffset = 0xB10;
            g_0000000141D31770[15].pType = nullptr;
            g_0000000141D31770[15].tSize.nSize = 0x28;
            g_0000000141D31770[15].tSize.nCountSize = -1;
            g_0000000141D31770[15].tSize.nCountOffset = -1;
            g_0000000141D31770[16].szName = "state0Sound";
            g_0000000141D31770[16].nKind = 3;
            g_0000000141D31770[16].nOffset = 0xB38;
            g_0000000141D31770[16].pType = nullptr;
            g_0000000141D31770[16].tSize.nSize = 0x28;
            g_0000000141D31770[16].tSize.nCountSize = -1;
            g_0000000141D31770[16].tSize.nCountOffset = -1;
            g_0000000141D31770[17].szName = "state1Sound";
            g_0000000141D31770[17].nKind = 3;
            g_0000000141D31770[17].nOffset = 0xB60;
            g_0000000141D31770[17].pType = nullptr;
            g_0000000141D31770[17].tSize.nSize = 0x28;
            g_0000000141D31770[17].tSize.nCountSize = -1;
            g_0000000141D31770[17].tSize.nCountOffset = -1;
            g_0000000141D31770[18].szName = "state2Sound";
            g_0000000141D31770[18].nKind = 3;
            g_0000000141D31770[18].nOffset = 0xB88;
            g_0000000141D31770[18].pType = nullptr;
            g_0000000141D31770[18].tSize.nSize = 0x28;
            g_0000000141D31770[18].tSize.nCountSize = -1;
            g_0000000141D31770[18].tSize.nCountOffset = -1;
            g_0000000141D31770[19].szName = "state1Tint";
            g_0000000141D31770[19].nKind = 4;
            g_0000000141D31770[19].nOffset = 0xBB0;
            g_0000000141D31770[19].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D31770[19].tSize.nSize = 0x10;
            g_0000000141D31770[19].tSize.nCountSize = -1;
            g_0000000141D31770[19].tSize.nCountOffset = -1;
            g_0000000141D31770[20].szName = "state2Tint";
            g_0000000141D31770[20].nKind = 4;
            g_0000000141D31770[20].nOffset = 0xBC0;
            g_0000000141D31770[20].pType = (const void*)sub_0000000140665A70("Color");
            g_0000000141D31770[20].tSize.nSize = 0x10;
            g_0000000141D31770[20].tSize.nCountSize = -1;
            g_0000000141D31770[20].tSize.nCountOffset = -1;
            new (&g_0000000141D31770[21]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014206434C);
        }
    }
    if (g_0000000142064348 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142064348);
        if (g_0000000142064348 == -1)
        {
            new (&g_0000000142064320) ThreeStateButtonWidget_00000001406B8F80("ThreeStateButtonWidget", (long long)sub_0000000140665A70("ButtonWidget"), g_0000000141D31770);
            atexit(sub_00000001415B8600);
            crt::_Init_thread_footer(&g_0000000142064348);
        }
    }
    return (EnumType_000000014014D5A0*)&g_0000000142064320;
}

