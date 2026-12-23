#include <new>
// The ControllerCursorParameters UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014173E098[];   // 0x000000014173E098

struct ControllerCursorParameters_00000001406643C0 : EnumType_000000014014D5A0
{
    ControllerCursorParameters_00000001406643C0(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014173E098;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415B6C40, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B6C40();   // 0x00000001415B6C40

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D2C820[];   // 0x0000000141D2C820
extern void* g_000000014205FC90;   // 0x000000014205FC90
extern int g_000000014205FCB8;   // 0x000000014205FCB8
extern int g_000000014205FCC0;   // 0x000000014205FCC0

// 0x00000001406643C0
EnumType_000000014014D5A0* sub_00000001406643C0()
{
    if (g_000000014205FCB8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FCB8);
        if (g_000000014205FCB8 == -1)
        {
            g_0000000141D2C820[0].nKind = 2;
            g_0000000141D2C820[0].nOffset = 0x88;
            g_0000000141D2C820[0].pType = nullptr;
            g_0000000141D2C820[0].tSize.nSize = 4;
            g_0000000141D2C820[0].tSize.nCountSize = -1;
            g_0000000141D2C820[0].tSize.nCountOffset = -1;
            g_0000000141D2C820[1].szName = "maxDragFactor";
            g_0000000141D2C820[1].nKind = 2;
            g_0000000141D2C820[1].nOffset = 0x8C;
            g_0000000141D2C820[1].pType = nullptr;
            g_0000000141D2C820[1].tSize.nSize = 4;
            g_0000000141D2C820[1].tSize.nCountSize = -1;
            g_0000000141D2C820[1].tSize.nCountOffset = -1;
            g_0000000141D2C820[2].szName = "minVariableDragVelocity";
            g_0000000141D2C820[2].nKind = 2;
            g_0000000141D2C820[2].nOffset = 0x90;
            g_0000000141D2C820[2].pType = nullptr;
            g_0000000141D2C820[2].tSize.nSize = 4;
            g_0000000141D2C820[2].tSize.nCountSize = -1;
            g_0000000141D2C820[2].tSize.nCountOffset = -1;
            g_0000000141D2C820[3].szName = "velocityCurve";
            g_0000000141D2C820[3].nKind = 4;
            g_0000000141D2C820[3].nOffset = 0x94;
            g_0000000141D2C820[3].pType = (const void*)sub_0000000140665A70("ControllerBezierCurve");
            g_0000000141D2C820[3].tSize.nSize = 0x20;
            g_0000000141D2C820[3].tSize.nCountSize = -1;
            g_0000000141D2C820[3].tSize.nCountOffset = -1;
            g_0000000141D2C820[4].szName = "snapPerpendicularMaxWidthMultiplier";
            g_0000000141D2C820[4].nKind = 2;
            g_0000000141D2C820[4].nOffset = 0xB4;
            g_0000000141D2C820[4].pType = nullptr;
            g_0000000141D2C820[4].tSize.nSize = 4;
            g_0000000141D2C820[4].tSize.nCountSize = -1;
            g_0000000141D2C820[4].tSize.nCountOffset = -1;
            g_0000000141D2C820[5].szName = "snapPerpendicularMinimumExpandedWidth";
            g_0000000141D2C820[5].nKind = 2;
            g_0000000141D2C820[5].nOffset = 0xB8;
            g_0000000141D2C820[5].pType = nullptr;
            g_0000000141D2C820[5].tSize.nSize = 4;
            g_0000000141D2C820[5].tSize.nCountSize = -1;
            g_0000000141D2C820[5].tSize.nCountOffset = -1;
            g_0000000141D2C820[6].szName = "snapBoundaryMargin";
            g_0000000141D2C820[6].nKind = 2;
            g_0000000141D2C820[6].nOffset = 0xBC;
            g_0000000141D2C820[6].pType = nullptr;
            g_0000000141D2C820[6].tSize.nSize = 4;
            g_0000000141D2C820[6].tSize.nCountSize = -1;
            g_0000000141D2C820[6].tSize.nCountOffset = -1;
            g_0000000141D2C820[7].szName = "snapEquivalentDistanceThreshold";
            g_0000000141D2C820[7].nKind = 2;
            g_0000000141D2C820[7].nOffset = 0xC0;
            g_0000000141D2C820[7].pType = nullptr;
            g_0000000141D2C820[7].tSize.nSize = 4;
            g_0000000141D2C820[7].tSize.nCountSize = -1;
            g_0000000141D2C820[7].tSize.nCountOffset = -1;
            g_0000000141D2C820[8].szName = "autoSteerWeight";
            g_0000000141D2C820[8].nKind = 2;
            g_0000000141D2C820[8].nOffset = 0xC4;
            g_0000000141D2C820[8].pType = nullptr;
            g_0000000141D2C820[8].tSize.nSize = 4;
            g_0000000141D2C820[8].tSize.nCountSize = -1;
            g_0000000141D2C820[8].tSize.nCountOffset = -1;
            g_0000000141D2C820[9].szName = "snappingAnimationSeconds";
            g_0000000141D2C820[9].nKind = 2;
            g_0000000141D2C820[9].nOffset = 0xC8;
            g_0000000141D2C820[9].pType = nullptr;
            g_0000000141D2C820[9].tSize.nSize = 4;
            g_0000000141D2C820[9].tSize.nCountSize = -1;
            g_0000000141D2C820[9].tSize.nCountOffset = -1;
            g_0000000141D2C820[10].szName = "snappingRepeatDelayFactor";
            g_0000000141D2C820[10].nKind = 2;
            g_0000000141D2C820[10].nOffset = 0xCC;
            g_0000000141D2C820[10].pType = nullptr;
            g_0000000141D2C820[10].tSize.nSize = 4;
            g_0000000141D2C820[10].tSize.nCountSize = -1;
            g_0000000141D2C820[10].tSize.nCountOffset = -1;
            g_0000000141D2C820[11].szName = "snappingRepeatRateFactor";
            g_0000000141D2C820[11].nKind = 2;
            g_0000000141D2C820[11].nOffset = 0xD4;
            g_0000000141D2C820[11].pType = nullptr;
            g_0000000141D2C820[11].tSize.nSize = 4;
            g_0000000141D2C820[11].tSize.nCountSize = -1;
            g_0000000141D2C820[11].tSize.nCountOffset = -1;
            g_0000000141D2C820[12].szName = "snappingMaximumRepeatDelaySeconds";
            g_0000000141D2C820[12].nKind = 2;
            g_0000000141D2C820[12].nOffset = 0xD0;
            g_0000000141D2C820[12].pType = nullptr;
            g_0000000141D2C820[12].tSize.nSize = 4;
            g_0000000141D2C820[12].tSize.nCountSize = -1;
            g_0000000141D2C820[12].tSize.nCountOffset = -1;
            g_0000000141D2C820[13].szName = "snappingMaximumRepeatRateSeconds";
            g_0000000141D2C820[13].nKind = 2;
            g_0000000141D2C820[13].nOffset = 0xD8;
            g_0000000141D2C820[13].pType = nullptr;
            g_0000000141D2C820[13].tSize.nSize = 4;
            g_0000000141D2C820[13].tSize.nCountSize = -1;
            g_0000000141D2C820[13].tSize.nCountOffset = -1;
            g_0000000141D2C820[14].szName = "cursorSelectionRadius";
            g_0000000141D2C820[14].nKind = 0;
            g_0000000141D2C820[14].nOffset = 0xDC;
            g_0000000141D2C820[14].pType = nullptr;
            g_0000000141D2C820[14].tSize.nSize = 4;
            g_0000000141D2C820[14].tSize.nCountSize = -1;
            g_0000000141D2C820[14].tSize.nCountOffset = -1;
            g_0000000141D2C820[15].szName = "magnetizeMinIdleTimeSeconds";
            g_0000000141D2C820[15].nKind = 2;
            g_0000000141D2C820[15].nOffset = 0xE0;
            g_0000000141D2C820[15].pType = nullptr;
            g_0000000141D2C820[15].tSize.nSize = 4;
            g_0000000141D2C820[15].tSize.nCountSize = -1;
            g_0000000141D2C820[15].tSize.nCountOffset = -1;
            g_0000000141D2C820[16].szName = "magnetizeDurationSeconds";
            g_0000000141D2C820[16].nKind = 2;
            g_0000000141D2C820[16].nOffset = 0xE4;
            g_0000000141D2C820[16].pType = nullptr;
            g_0000000141D2C820[16].tSize.nSize = 4;
            g_0000000141D2C820[16].tSize.nCountSize = -1;
            g_0000000141D2C820[16].tSize.nCountOffset = -1;
            g_0000000141D2C820[17].szName = "magnetizeMinDetectionDistance";
            g_0000000141D2C820[17].nKind = 2;
            g_0000000141D2C820[17].nOffset = 0xE8;
            g_0000000141D2C820[17].pType = nullptr;
            g_0000000141D2C820[17].tSize.nSize = 4;
            g_0000000141D2C820[17].tSize.nCountSize = -1;
            g_0000000141D2C820[17].tSize.nCountOffset = -1;
            g_0000000141D2C820[18].szName = "magnetizeMaxDetectionDistance";
            g_0000000141D2C820[18].nKind = 2;
            g_0000000141D2C820[18].nOffset = 0xEC;
            g_0000000141D2C820[18].pType = nullptr;
            g_0000000141D2C820[18].tSize.nSize = 4;
            g_0000000141D2C820[18].tSize.nCountSize = -1;
            g_0000000141D2C820[18].tSize.nCountOffset = -1;
            g_0000000141D2C820[19].szName = "magnetizePositionEdgePadding";
            g_0000000141D2C820[19].nKind = 2;
            g_0000000141D2C820[19].nOffset = 0xF0;
            g_0000000141D2C820[19].pType = nullptr;
            g_0000000141D2C820[19].tSize.nSize = 4;
            g_0000000141D2C820[19].tSize.nCountSize = -1;
            g_0000000141D2C820[19].tSize.nCountOffset = -1;
            g_0000000141D2C820[20].szName = "cursorAccelerationTimeSeconds";
            g_0000000141D2C820[20].nKind = 2;
            g_0000000141D2C820[20].nOffset = 0xF4;
            g_0000000141D2C820[20].pType = nullptr;
            g_0000000141D2C820[20].tSize.nSize = 4;
            g_0000000141D2C820[20].tSize.nCountSize = -1;
            g_0000000141D2C820[20].tSize.nCountOffset = -1;
            g_0000000141D2C820[21].szName = "flickMaximumTimeSeconds";
            g_0000000141D2C820[21].nKind = 2;
            g_0000000141D2C820[21].nOffset = 0xF8;
            g_0000000141D2C820[21].pType = nullptr;
            g_0000000141D2C820[21].tSize.nSize = 4;
            g_0000000141D2C820[21].tSize.nCountSize = -1;
            g_0000000141D2C820[21].tSize.nCountOffset = -1;
            g_0000000141D2C820[22].szName = "flickFullStickInputThreshold";
            g_0000000141D2C820[22].nKind = 2;
            g_0000000141D2C820[22].nOffset = 0xFC;
            g_0000000141D2C820[22].pType = nullptr;
            g_0000000141D2C820[22].tSize.nSize = 4;
            g_0000000141D2C820[22].tSize.nCountSize = -1;
            g_0000000141D2C820[22].tSize.nCountOffset = -1;
            g_0000000141D2C820[23].szName = "holdInputRecaptureTimeSeconds";
            g_0000000141D2C820[23].nKind = 2;
            g_0000000141D2C820[23].nOffset = 0x100;
            g_0000000141D2C820[23].pType = nullptr;
            g_0000000141D2C820[23].tSize.nSize = 4;
            g_0000000141D2C820[23].tSize.nCountSize = -1;
            g_0000000141D2C820[23].tSize.nCountOffset = -1;
            g_0000000141D2C820[24].szName = "cursorSnapInitialInputDelaySeconds";
            g_0000000141D2C820[24].nKind = 2;
            g_0000000141D2C820[24].nOffset = 0x104;
            g_0000000141D2C820[24].pType = nullptr;
            g_0000000141D2C820[24].tSize.nSize = 4;
            g_0000000141D2C820[24].tSize.nCountSize = -1;
            g_0000000141D2C820[24].tSize.nCountOffset = -1;
            new (&g_0000000141D2C820[25]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_000000014205FCB8);
        }
    }
    if (g_000000014205FCC0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_000000014205FCC0);
        if (g_000000014205FCC0 == -1)
        {
            new (&g_000000014205FC90) ControllerCursorParameters_00000001406643C0("ControllerCursorParameters", (long long)sub_0000000140665A70("Widget"), g_0000000141D2C820);
            atexit(sub_00000001415B6C40);
            crt::_Init_thread_footer(&g_000000014205FCC0);
        }
    }
    return (EnumType_000000014014D5A0*)&g_000000014205FC90;
}

