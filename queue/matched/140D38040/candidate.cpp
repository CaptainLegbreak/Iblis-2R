#include <new>
// The Camera3DWidget UI type: built on first use from its name, its base type and its table of properties.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern char g_000000014179E138[];   // 0x000000014179E138

struct Camera3DWidget_0000000140D38040 : EnumType_000000014014D5A0
{
    Camera3DWidget_0000000140D38040(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)
    {
        pVtbl = g_000000014179E138;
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
// the end. The type's destructor runs from the function handed to atexit, 0x00000001415D7710, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415D7710();   // 0x00000001415D7710

// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the
// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.
typedef __declspec(align(16)) Property_1401F0850 AlignedProperty;
extern AlignedProperty g_0000000141D37250[];   // 0x0000000141D37250
extern void* g_0000000142620C58;   // 0x0000000142620C58
extern int g_0000000142620C80;   // 0x0000000142620C80
extern int g_0000000142620C54;   // 0x0000000142620C54

// 0x0000000140D38040
EnumType_000000014014D5A0* sub_0000000140D38040()
{
    if (g_0000000142620C80 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142620C80);
        if (g_0000000142620C80 == -1)
        {
            g_0000000141D37250[0].nKind = 2;
            g_0000000141D37250[0].nOffset = 0x88;
            g_0000000141D37250[0].pType = nullptr;
            g_0000000141D37250[0].tSize.nSize = 4;
            g_0000000141D37250[0].tSize.nCountSize = -1;
            g_0000000141D37250[0].tSize.nCountOffset = -1;
            g_0000000141D37250[1].szName = "pitchDegrees";
            g_0000000141D37250[1].nKind = 2;
            g_0000000141D37250[1].nOffset = 0x8C;
            g_0000000141D37250[1].pType = nullptr;
            g_0000000141D37250[1].tSize.nSize = 4;
            g_0000000141D37250[1].tSize.nCountSize = -1;
            g_0000000141D37250[1].tSize.nCountOffset = -1;
            g_0000000141D37250[2].szName = "fovDegrees";
            g_0000000141D37250[2].nKind = 2;
            g_0000000141D37250[2].nOffset = 0x90;
            g_0000000141D37250[2].pType = nullptr;
            g_0000000141D37250[2].tSize.nSize = 4;
            g_0000000141D37250[2].tSize.nCountSize = -1;
            g_0000000141D37250[2].tSize.nCountOffset = -1;
            g_0000000141D37250[3].szName = "position";
            g_0000000141D37250[3].nKind = 4;
            g_0000000141D37250[3].nOffset = 0x94;
            g_0000000141D37250[3].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[3].tSize.nSize = 0xC;
            g_0000000141D37250[3].tSize.nCountSize = -1;
            g_0000000141D37250[3].tSize.nCountOffset = -1;
            g_0000000141D37250[4].szName = "isCaptureCamera";
            g_0000000141D37250[4].nKind = 1;
            g_0000000141D37250[4].nOffset = 0xA0;
            g_0000000141D37250[4].pType = nullptr;
            g_0000000141D37250[4].tSize.nSize = 1;
            g_0000000141D37250[4].tSize.nCountSize = -1;
            g_0000000141D37250[4].tSize.nCountOffset = -1;
            g_0000000141D37250[5].szName = "activateOnMessage";
            g_0000000141D37250[5].nKind = 6;
            g_0000000141D37250[5].nOffset = 0xA8;
            g_0000000141D37250[5].pType = nullptr;
            g_0000000141D37250[5].tSize.nSize = 0x20;
            g_0000000141D37250[5].tSize.nCountSize = -1;
            g_0000000141D37250[5].tSize.nCountOffset = -1;
            g_0000000141D37250[6].szName = "activateOnOpened";
            g_0000000141D37250[6].nKind = 1;
            g_0000000141D37250[6].nOffset = 0xC8;
            g_0000000141D37250[6].pType = nullptr;
            g_0000000141D37250[6].tSize.nSize = 1;
            g_0000000141D37250[6].tSize.nCountSize = -1;
            g_0000000141D37250[6].tSize.nCountOffset = -1;
            g_0000000141D37250[7].szName = "activateAlways";
            g_0000000141D37250[7].nKind = 1;
            g_0000000141D37250[7].nOffset = 0x160;
            g_0000000141D37250[7].pType = nullptr;
            g_0000000141D37250[7].tSize.nSize = 1;
            g_0000000141D37250[7].tSize.nCountSize = -1;
            g_0000000141D37250[7].tSize.nCountOffset = -1;
            g_0000000141D37250[8].szName = "frustumBoundsMin";
            g_0000000141D37250[8].nKind = 4;
            g_0000000141D37250[8].nOffset = 0xCC;
            g_0000000141D37250[8].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[8].tSize.nSize = 0xC;
            g_0000000141D37250[8].tSize.nCountSize = -1;
            g_0000000141D37250[8].tSize.nCountOffset = -1;
            g_0000000141D37250[9].szName = "frustumBoundsMax";
            g_0000000141D37250[9].nKind = 4;
            g_0000000141D37250[9].nOffset = 0xD8;
            g_0000000141D37250[9].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[9].tSize.nSize = 0xC;
            g_0000000141D37250[9].tSize.nCountSize = -1;
            g_0000000141D37250[9].tSize.nCountOffset = -1;
            g_0000000141D37250[10].szName = "captureOffset";
            g_0000000141D37250[10].nKind = 4;
            g_0000000141D37250[10].nOffset = 0xE4;
            g_0000000141D37250[10].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[10].tSize.nSize = 0xC;
            g_0000000141D37250[10].tSize.nCountSize = -1;
            g_0000000141D37250[10].tSize.nCountOffset = -1;
            g_0000000141D37250[11].szName = "playerBoundsMin";
            g_0000000141D37250[11].nKind = 4;
            g_0000000141D37250[11].nOffset = 0xF0;
            g_0000000141D37250[11].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[11].tSize.nSize = 0xC;
            g_0000000141D37250[11].tSize.nCountSize = -1;
            g_0000000141D37250[11].tSize.nCountOffset = -1;
            g_0000000141D37250[12].szName = "playerBoundsMax";
            g_0000000141D37250[12].nKind = 4;
            g_0000000141D37250[12].nOffset = 0xFC;
            g_0000000141D37250[12].pType = (const void*)sub_0000000140665A70("bcVec3");
            g_0000000141D37250[12].tSize.nSize = 0xC;
            g_0000000141D37250[12].tSize.nCountSize = -1;
            g_0000000141D37250[12].tSize.nCountOffset = -1;
            g_0000000141D37250[13].szName = "enableOutdoorShadow";
            g_0000000141D37250[13].nKind = 1;
            g_0000000141D37250[13].nOffset = 0x108;
            g_0000000141D37250[13].pType = nullptr;
            g_0000000141D37250[13].tSize.nSize = 1;
            g_0000000141D37250[13].tSize.nCountSize = -1;
            g_0000000141D37250[13].tSize.nCountOffset = -1;
            g_0000000141D37250[14].szName = "overrideFrustumBoundsOnActivate";
            g_0000000141D37250[14].nKind = 1;
            g_0000000141D37250[14].nOffset = 0xC9;
            g_0000000141D37250[14].pType = nullptr;
            g_0000000141D37250[14].tSize.nSize = 1;
            g_0000000141D37250[14].tSize.nCountSize = -1;
            g_0000000141D37250[14].tSize.nCountOffset = -1;
            g_0000000141D37250[15].szName = "overrideFrustumBoundsAlways";
            g_0000000141D37250[15].nKind = 1;
            g_0000000141D37250[15].nOffset = 0x161;
            g_0000000141D37250[15].pType = nullptr;
            g_0000000141D37250[15].tSize.nSize = 1;
            g_0000000141D37250[15].tSize.nCountSize = -1;
            g_0000000141D37250[15].tSize.nCountOffset = -1;
            g_0000000141D37250[16].szName = "visDataPath";
            g_0000000141D37250[16].nKind = 3;
            g_0000000141D37250[16].nOffset = 0x110;
            g_0000000141D37250[16].pType = nullptr;
            g_0000000141D37250[16].tSize.nSize = 0x28;
            g_0000000141D37250[16].tSize.nCountSize = -1;
            g_0000000141D37250[16].tSize.nCountOffset = -1;
            g_0000000141D37250[17].szName = "iblDataPath";
            g_0000000141D37250[17].nKind = 3;
            g_0000000141D37250[17].nOffset = 0x138;
            g_0000000141D37250[17].pType = nullptr;
            g_0000000141D37250[17].tSize.nSize = 0x28;
            g_0000000141D37250[17].tSize.nCountSize = -1;
            g_0000000141D37250[17].tSize.nCountOffset = -1;
            new (&g_0000000141D37250[18]) Property_1401F0850{ nullptr, 0, 0, nullptr, {} };
            crt::_Init_thread_footer(&g_0000000142620C80);
        }
    }
    if (g_0000000142620C54 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142620C54);
        if (g_0000000142620C54 == -1)
        {
            new (&g_0000000142620C58) Camera3DWidget_0000000140D38040("Camera3DWidget", (long long)sub_0000000140665A70("Widget"), g_0000000141D37250);
            atexit(sub_00000001415D7710);
            crt::_Init_thread_footer(&g_0000000142620C54);
        }
    }
    return (EnumType_000000014014D5A0*)&g_0000000142620C58;
}

