#include <new>
// The ControllerCursorParameters UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nBase, const void* pProperties);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern char g_0000000141651410[];   // 0x0000000141651410

struct ControllerCursorParameters_00000001405F4A80 : EnumType_0000000140122310
{
    ControllerCursorParameters_00000001405F4A80(const char* szName, long long nBase, const void* pProperties) : EnumType_0000000140122310(szName, nBase, pProperties)
    {
        pVtbl = g_0000000141651410;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415284C0, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_00000001415284C0();   // 0x00000001415284C0

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401AE120 AlignedProperty;
extern AlignedProperty g_0000000141C3D600[];   // 0x0000000141C3D600
extern void* g_0000000141F70880;   // 0x0000000141F70880
extern int g_0000000141F708A8;   // 0x0000000141F708A8
extern int g_0000000141F708B0;   // 0x0000000141F708B0

// 0x00000001405F4A80
EnumType_0000000140122310* sub_00000001405F4A80()
{
    if (g_0000000141F708A8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F708A8);
        if (g_0000000141F708A8 == -1)
        {
            g_0000000141C3D600[0].nKind = 2;
            g_0000000141C3D600[0].nOffset = 0x88;
            g_0000000141C3D600[0].pType = nullptr;
            g_0000000141C3D600[0].tSize.nSize = 4;
            g_0000000141C3D600[0].tSize.nCountSize = -1;
            g_0000000141C3D600[0].tSize.nCountOffset = -1;
            g_0000000141C3D600[1].szName = "maxDragFactor";
            g_0000000141C3D600[1].nKind = 2;
            g_0000000141C3D600[1].nOffset = 0x8C;
            g_0000000141C3D600[1].pType = nullptr;
            g_0000000141C3D600[1].tSize.nSize = 4;
            g_0000000141C3D600[1].tSize.nCountSize = -1;
            g_0000000141C3D600[1].tSize.nCountOffset = -1;
            g_0000000141C3D600[2].szName = "minVariableDragVelocity";
            g_0000000141C3D600[2].nKind = 2;
            g_0000000141C3D600[2].nOffset = 0x90;
            g_0000000141C3D600[2].pType = nullptr;
            g_0000000141C3D600[2].tSize.nSize = 4;
            g_0000000141C3D600[2].tSize.nCountSize = -1;
            g_0000000141C3D600[2].tSize.nCountOffset = -1;
            g_0000000141C3D600[3].szName = "velocityCurve";
            g_0000000141C3D600[3].nKind = 4;
            g_0000000141C3D600[3].nOffset = 0x94;
            g_0000000141C3D600[3].pType = (const void*)sub_00000001405F6130("ControllerBezierCurve");
            g_0000000141C3D600[3].tSize.nSize = 0x20;
            g_0000000141C3D600[3].tSize.nCountSize = -1;
            g_0000000141C3D600[3].tSize.nCountOffset = -1;
            g_0000000141C3D600[4].szName = "snapPerpendicularMaxWidthMultiplier";
            g_0000000141C3D600[4].nKind = 2;
            g_0000000141C3D600[4].nOffset = 0xB4;
            g_0000000141C3D600[4].pType = nullptr;
            g_0000000141C3D600[4].tSize.nSize = 4;
            g_0000000141C3D600[4].tSize.nCountSize = -1;
            g_0000000141C3D600[4].tSize.nCountOffset = -1;
            g_0000000141C3D600[5].szName = "snapPerpendicularMinimumExpandedWidth";
            g_0000000141C3D600[5].nKind = 2;
            g_0000000141C3D600[5].nOffset = 0xB8;
            g_0000000141C3D600[5].pType = nullptr;
            g_0000000141C3D600[5].tSize.nSize = 4;
            g_0000000141C3D600[5].tSize.nCountSize = -1;
            g_0000000141C3D600[5].tSize.nCountOffset = -1;
            g_0000000141C3D600[6].szName = "snapBoundaryMargin";
            g_0000000141C3D600[6].nKind = 2;
            g_0000000141C3D600[6].nOffset = 0xBC;
            g_0000000141C3D600[6].pType = nullptr;
            g_0000000141C3D600[6].tSize.nSize = 4;
            g_0000000141C3D600[6].tSize.nCountSize = -1;
            g_0000000141C3D600[6].tSize.nCountOffset = -1;
            g_0000000141C3D600[7].szName = "snapEquivalentDistanceThreshold";
            g_0000000141C3D600[7].nKind = 2;
            g_0000000141C3D600[7].nOffset = 0xC0;
            g_0000000141C3D600[7].pType = nullptr;
            g_0000000141C3D600[7].tSize.nSize = 4;
            g_0000000141C3D600[7].tSize.nCountSize = -1;
            g_0000000141C3D600[7].tSize.nCountOffset = -1;
            g_0000000141C3D600[8].szName = "autoSteerWeight";
            g_0000000141C3D600[8].nKind = 2;
            g_0000000141C3D600[8].nOffset = 0xC4;
            g_0000000141C3D600[8].pType = nullptr;
            g_0000000141C3D600[8].tSize.nSize = 4;
            g_0000000141C3D600[8].tSize.nCountSize = -1;
            g_0000000141C3D600[8].tSize.nCountOffset = -1;
            g_0000000141C3D600[9].szName = "snappingAnimationSeconds";
            g_0000000141C3D600[9].nKind = 2;
            g_0000000141C3D600[9].nOffset = 0xC8;
            g_0000000141C3D600[9].pType = nullptr;
            g_0000000141C3D600[9].tSize.nSize = 4;
            g_0000000141C3D600[9].tSize.nCountSize = -1;
            g_0000000141C3D600[9].tSize.nCountOffset = -1;
            g_0000000141C3D600[10].szName = "snappingRepeatDelayFactor";
            g_0000000141C3D600[10].nKind = 2;
            g_0000000141C3D600[10].nOffset = 0xCC;
            g_0000000141C3D600[10].pType = nullptr;
            g_0000000141C3D600[10].tSize.nSize = 4;
            g_0000000141C3D600[10].tSize.nCountSize = -1;
            g_0000000141C3D600[10].tSize.nCountOffset = -1;
            g_0000000141C3D600[11].szName = "snappingRepeatRateFactor";
            g_0000000141C3D600[11].nKind = 2;
            g_0000000141C3D600[11].nOffset = 0xD4;
            g_0000000141C3D600[11].pType = nullptr;
            g_0000000141C3D600[11].tSize.nSize = 4;
            g_0000000141C3D600[11].tSize.nCountSize = -1;
            g_0000000141C3D600[11].tSize.nCountOffset = -1;
            g_0000000141C3D600[12].szName = "snappingMaximumRepeatDelaySeconds";
            g_0000000141C3D600[12].nKind = 2;
            g_0000000141C3D600[12].nOffset = 0xD0;
            g_0000000141C3D600[12].pType = nullptr;
            g_0000000141C3D600[12].tSize.nSize = 4;
            g_0000000141C3D600[12].tSize.nCountSize = -1;
            g_0000000141C3D600[12].tSize.nCountOffset = -1;
            g_0000000141C3D600[13].szName = "snappingMaximumRepeatRateSeconds";
            g_0000000141C3D600[13].nKind = 2;
            g_0000000141C3D600[13].nOffset = 0xD8;
            g_0000000141C3D600[13].pType = nullptr;
            g_0000000141C3D600[13].tSize.nSize = 4;
            g_0000000141C3D600[13].tSize.nCountSize = -1;
            g_0000000141C3D600[13].tSize.nCountOffset = -1;
            g_0000000141C3D600[14].szName = "cursorSelectionRadius";
            g_0000000141C3D600[14].nKind = 0;
            g_0000000141C3D600[14].nOffset = 0xDC;
            g_0000000141C3D600[14].pType = nullptr;
            g_0000000141C3D600[14].tSize.nSize = 4;
            g_0000000141C3D600[14].tSize.nCountSize = -1;
            g_0000000141C3D600[14].tSize.nCountOffset = -1;
            g_0000000141C3D600[15].szName = "magnetizeMinIdleTimeSeconds";
            g_0000000141C3D600[15].nKind = 2;
            g_0000000141C3D600[15].nOffset = 0xE0;
            g_0000000141C3D600[15].pType = nullptr;
            g_0000000141C3D600[15].tSize.nSize = 4;
            g_0000000141C3D600[15].tSize.nCountSize = -1;
            g_0000000141C3D600[15].tSize.nCountOffset = -1;
            g_0000000141C3D600[16].szName = "magnetizeDurationSeconds";
            g_0000000141C3D600[16].nKind = 2;
            g_0000000141C3D600[16].nOffset = 0xE4;
            g_0000000141C3D600[16].pType = nullptr;
            g_0000000141C3D600[16].tSize.nSize = 4;
            g_0000000141C3D600[16].tSize.nCountSize = -1;
            g_0000000141C3D600[16].tSize.nCountOffset = -1;
            g_0000000141C3D600[17].szName = "magnetizeMinDetectionDistance";
            g_0000000141C3D600[17].nKind = 2;
            g_0000000141C3D600[17].nOffset = 0xE8;
            g_0000000141C3D600[17].pType = nullptr;
            g_0000000141C3D600[17].tSize.nSize = 4;
            g_0000000141C3D600[17].tSize.nCountSize = -1;
            g_0000000141C3D600[17].tSize.nCountOffset = -1;
            g_0000000141C3D600[18].szName = "magnetizeMaxDetectionDistance";
            g_0000000141C3D600[18].nKind = 2;
            g_0000000141C3D600[18].nOffset = 0xEC;
            g_0000000141C3D600[18].pType = nullptr;
            g_0000000141C3D600[18].tSize.nSize = 4;
            g_0000000141C3D600[18].tSize.nCountSize = -1;
            g_0000000141C3D600[18].tSize.nCountOffset = -1;
            g_0000000141C3D600[19].szName = "magnetizePositionEdgePadding";
            g_0000000141C3D600[19].nKind = 2;
            g_0000000141C3D600[19].nOffset = 0xF0;
            g_0000000141C3D600[19].pType = nullptr;
            g_0000000141C3D600[19].tSize.nSize = 4;
            g_0000000141C3D600[19].tSize.nCountSize = -1;
            g_0000000141C3D600[19].tSize.nCountOffset = -1;
            g_0000000141C3D600[20].szName = "cursorAccelerationTimeSeconds";
            g_0000000141C3D600[20].nKind = 2;
            g_0000000141C3D600[20].nOffset = 0xF4;
            g_0000000141C3D600[20].pType = nullptr;
            g_0000000141C3D600[20].tSize.nSize = 4;
            g_0000000141C3D600[20].tSize.nCountSize = -1;
            g_0000000141C3D600[20].tSize.nCountOffset = -1;
            g_0000000141C3D600[21].szName = "flickMaximumTimeSeconds";
            g_0000000141C3D600[21].nKind = 2;
            g_0000000141C3D600[21].nOffset = 0xF8;
            g_0000000141C3D600[21].pType = nullptr;
            g_0000000141C3D600[21].tSize.nSize = 4;
            g_0000000141C3D600[21].tSize.nCountSize = -1;
            g_0000000141C3D600[21].tSize.nCountOffset = -1;
            g_0000000141C3D600[22].szName = "flickFullStickInputThreshold";
            g_0000000141C3D600[22].nKind = 2;
            g_0000000141C3D600[22].nOffset = 0xFC;
            g_0000000141C3D600[22].pType = nullptr;
            g_0000000141C3D600[22].tSize.nSize = 4;
            g_0000000141C3D600[22].tSize.nCountSize = -1;
            g_0000000141C3D600[22].tSize.nCountOffset = -1;
            g_0000000141C3D600[23].szName = "holdInputRecaptureTimeSeconds";
            g_0000000141C3D600[23].nKind = 2;
            g_0000000141C3D600[23].nOffset = 0x100;
            g_0000000141C3D600[23].pType = nullptr;
            g_0000000141C3D600[23].tSize.nSize = 4;
            g_0000000141C3D600[23].tSize.nCountSize = -1;
            g_0000000141C3D600[23].tSize.nCountOffset = -1;
            g_0000000141C3D600[24].szName = "cursorSnapInitialInputDelaySeconds";
            g_0000000141C3D600[24].nKind = 2;
            g_0000000141C3D600[24].nOffset = 0x104;
            g_0000000141C3D600[24].pType = nullptr;
            g_0000000141C3D600[24].tSize.nSize = 4;
            g_0000000141C3D600[24].tSize.nCountSize = -1;
            g_0000000141C3D600[24].tSize.nCountOffset = -1;
            new (&g_0000000141C3D600[25]) Property_1401AE120{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000141F708A8);
        }
    }
    if (g_0000000141F708B0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F708B0);
        if (g_0000000141F708B0 == -1)
        {
            new (&g_0000000141F70880) ControllerCursorParameters_00000001405F4A80("ControllerCursorParameters", (long long)sub_00000001405F6130("Widget"), g_0000000141C3D600);
            atexit(sub_00000001415284C0);
            crt::_Init_thread_footer(&g_0000000141F708B0);
        }
    }
    return (EnumType_0000000140122310*)&g_0000000141F70880;
}

