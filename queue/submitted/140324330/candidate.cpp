// The Debug build's source for this function (Iblis-2R-Debug 0x140D92FF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
struct Object_1409F3E10;
struct Object_140D92FF0;
struct Object_140D92FF0_1;
struct Object_140D92FF0_2;
struct UNIT;
struct Object_140D92FF0_2
{
    Object_140D92FF0_1* p00;                // 0x00
    UNIT* p08;                              // 0x08
};
struct Object_140D92FF0_1
{
    char _unk0x00[0x17680];
    unsigned char n1A610;                   // 0x1A610
};
struct Object_140D92FF0
{
    int an00[1];                            // 0x00
    char _unk0x04[0x14];
    int an18[1];                            // 0x18
};

static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int UnitGetClassEx(Object_1409F3E10* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Unit;
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
static __forceinline void Call_UNITS_ChangeAnimMode(UNIT* a0, int a1) { UNITS_ChangeAnimMode((Unit*)a0, a1); }

// 0x0000000140324330
void sub_0000000140324330(Object_140D92FF0_2* pArg1)
{ Object_140D92FF0_2*& l_pArg1 = pArg1;
    Object_140D92FF0* pLocal1 = (Object_140D92FF0*)(&l_pArg1->p00->n1A610);
    int nLocal2 = 0;
    switch (UnitGetClassEx((Object_1409F3E10*)l_pArg1->p08, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Objects\\Objects.cpp", 900))
    {
    case 584:
        nLocal2 = 0;
        break;
    case 585:
        nLocal2 = 1;
        break;
    case 586:
        nLocal2 = 2;
        break;
    default:
        return;
    }
    pLocal1->an00[nLocal2] = UnitGetIdEx(l_pArg1->p08, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Objects\\Objects.cpp", 913);
    Call_UNITS_ChangeAnimMode(l_pArg1->p08, pLocal1->an18[nLocal2]);
}
