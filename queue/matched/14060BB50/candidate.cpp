#include <new>
// The ToggleButtonWidget UI type: built on first use from its name, its base type and its table of properties.
struct WidgetType
{
    WidgetType(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~WidgetType();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141652AE0[];   // 0x0000000141652AE0

struct ToggleButtonWidget_000000014060BB50 : WidgetType
{
    ToggleButtonWidget_000000014060BB50(const char* szName, long long nBase, const void* pProperties) : WidgetType(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141652AE0;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415288C0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_00000001415288C0();   // 0x00000001415288C0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3F370[];   // 0x0000000141C3F370
extern void* g_0000000141F70C60;   // 0x0000000141F70C60
extern int g_0000000141F70C58;   // 0x0000000141F70C58
extern int g_0000000141F70C54;   // 0x0000000141F70C54

// 0x000000014060BB50
WidgetType* sub_000000014060BB50()
{
    if (g_0000000141F70C58 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70C58);
        if (g_0000000141F70C58 == -1)
        {
            g_0000000141C3F370[0].nKind = 1;
            g_0000000141C3F370[0].nOffset = 0xA88;
            g_0000000141C3F370[0].pType = nullptr;
            g_0000000141C3F370[0].tSize.nSize = 1;
            g_0000000141C3F370[0].tSize.nCountSize = -1;
            g_0000000141C3F370[0].tSize.nCountOffset = -1;
            g_0000000141C3F370[1].szName = "untoggledFrame";
            g_0000000141C3F370[1].nKind = 0;
            g_0000000141C3F370[1].nOffset = 0xA8C;
            g_0000000141C3F370[1].pType = nullptr;
            g_0000000141C3F370[1].tSize.nSize = 4;
            g_0000000141C3F370[1].tSize.nCountSize = -1;
            g_0000000141C3F370[1].tSize.nCountOffset = -1;
            g_0000000141C3F370[2].szName = "untoggledPressedFrame";
            g_0000000141C3F370[2].nKind = 0;
            g_0000000141C3F370[2].nOffset = 0xA90;
            g_0000000141C3F370[2].pType = nullptr;
            g_0000000141C3F370[2].tSize.nSize = 4;
            g_0000000141C3F370[2].tSize.nCountSize = -1;
            g_0000000141C3F370[2].tSize.nCountOffset = -1;
            g_0000000141C3F370[3].szName = "untoggledHoveredFrame";
            g_0000000141C3F370[3].nKind = 0;
            g_0000000141C3F370[3].nOffset = 0xA94;
            g_0000000141C3F370[3].pType = nullptr;
            g_0000000141C3F370[3].tSize.nSize = 4;
            g_0000000141C3F370[3].tSize.nCountSize = -1;
            g_0000000141C3F370[3].tSize.nCountOffset = -1;
            g_0000000141C3F370[4].szName = "untoggledDisabledFrame";
            g_0000000141C3F370[4].nKind = 0;
            g_0000000141C3F370[4].nOffset = 0xA98;
            g_0000000141C3F370[4].pType = nullptr;
            g_0000000141C3F370[4].tSize.nSize = 4;
            g_0000000141C3F370[4].tSize.nCountSize = -1;
            g_0000000141C3F370[4].tSize.nCountOffset = -1;
            g_0000000141C3F370[5].szName = "toggledFrame";
            g_0000000141C3F370[5].nKind = 0;
            g_0000000141C3F370[5].nOffset = 0xA9C;
            g_0000000141C3F370[5].pType = nullptr;
            g_0000000141C3F370[5].tSize.nSize = 4;
            g_0000000141C3F370[5].tSize.nCountSize = -1;
            g_0000000141C3F370[5].tSize.nCountOffset = -1;
            g_0000000141C3F370[6].szName = "toggledPressedFrame";
            g_0000000141C3F370[6].nKind = 0;
            g_0000000141C3F370[6].nOffset = 0xAA0;
            g_0000000141C3F370[6].pType = nullptr;
            g_0000000141C3F370[6].tSize.nSize = 4;
            g_0000000141C3F370[6].tSize.nCountSize = -1;
            g_0000000141C3F370[6].tSize.nCountOffset = -1;
            g_0000000141C3F370[7].szName = "toggledHoveredFrame";
            g_0000000141C3F370[7].nKind = 0;
            g_0000000141C3F370[7].nOffset = 0xAA4;
            g_0000000141C3F370[7].pType = nullptr;
            g_0000000141C3F370[7].tSize.nSize = 4;
            g_0000000141C3F370[7].tSize.nCountSize = -1;
            g_0000000141C3F370[7].tSize.nCountOffset = -1;
            g_0000000141C3F370[8].szName = "toggledDisabledFrame";
            g_0000000141C3F370[8].nKind = 0;
            g_0000000141C3F370[8].nOffset = 0xAA8;
            g_0000000141C3F370[8].pType = nullptr;
            g_0000000141C3F370[8].tSize.nSize = 4;
            g_0000000141C3F370[8].tSize.nCountSize = -1;
            g_0000000141C3F370[8].tSize.nCountOffset = -1;
            g_0000000141C3F370[9].szName = "toggledSound";
            g_0000000141C3F370[9].nKind = 3;
            g_0000000141C3F370[9].nOffset = 0xAB0;
            g_0000000141C3F370[9].pType = nullptr;
            g_0000000141C3F370[9].tSize.nSize = 0x28;
            g_0000000141C3F370[9].tSize.nCountSize = -1;
            g_0000000141C3F370[9].tSize.nCountOffset = -1;
            g_0000000141C3F370[10].szName = "untoggledSound";
            g_0000000141C3F370[10].nKind = 3;
            g_0000000141C3F370[10].nOffset = 0xAD8;
            g_0000000141C3F370[10].pType = nullptr;
            g_0000000141C3F370[10].tSize.nSize = 0x28;
            g_0000000141C3F370[10].tSize.nCountSize = -1;
            g_0000000141C3F370[10].tSize.nCountOffset = -1;
            g_0000000141C3F370[11].szName = "toggledTint";
            g_0000000141C3F370[11].nKind = 4;
            g_0000000141C3F370[11].nOffset = 0xB00;
            g_0000000141C3F370[11].pType = (const void*)sub_00000001405F6130("Color");
            g_0000000141C3F370[11].tSize.nSize = 0x10;
            g_0000000141C3F370[11].tSize.nCountSize = -1;
            g_0000000141C3F370[11].tSize.nCountOffset = -1;
            new (&g_0000000141C3F370[12]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F70C58);
        }
    }
    if (g_0000000141F70C54 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F70C54);
        if (g_0000000141F70C54 == -1)
        {
            new (&g_0000000141F70C60) ToggleButtonWidget_000000014060BB50("ToggleButtonWidget", (long long)sub_00000001405F6130("ButtonWidget"), g_0000000141C3F370);
            atexit(sub_00000001415288C0);
            crt::_Init_thread_footer(&g_0000000141F70C54);
        }
    }
    return (WidgetType*)&g_0000000141F70C60;
}

