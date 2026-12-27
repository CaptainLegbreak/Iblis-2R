// The Debug build's source for this function (Iblis-2R-Debug 0x140C39C90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
}

}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_140AF0030 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0030;
struct UNIT;
struct Object_140AF0030
{
    char _unk0x00[0xE];
    short n0E;                              // 0x0E
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0030* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0030(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef BC_ASSERT
}
namespace dbg_140AF0260 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0260;
struct UNIT;
struct Object_140AF0260
{
    char _unk0x00[0xC];
    short n0C;                              // 0x0C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0260* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0260(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0260* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0C;
}
#undef BC_ASSERT
}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_140C99D50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C9ED20;
struct UNIT;
struct Object_140C99D50;
struct Object_140C99D50
{
    char _unk0x00[0xE8];
    int nE8;                            // 0xE8
    int nEC;                            // 0xEC
};

static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }

static __forceinline UNIT* SUNIT_GetOwner(void* pArg1, void* hUnit)
{
    BC_ASSERT_TEXT(hUnit, "hUnit");
    if (!hUnit)
    {
        return 0;
    }
    Object_140C99D50* pLocal1 = (Object_140C99D50*)hUnit;
    if (!sub_00000001409F3980((UNIT*)hUnit, 0x400))
    {
        return 0;
    }
    return (UNIT*)Call_sub_000000014032BC80((Object_140C9ED20*)pArg1, pLocal1->nE8, pLocal1->nEC);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
struct D2GameStrc;
struct Record_1400C5F30;
struct UNIT;
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};
struct Record_1400C5F30
{
    char _unk0x00[0x46];
    short an46[1];                          // 0x46
    char _unk0x48[0x28];
    int an70[1];                            // 0x70
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline int UNITS_GetUnitClassId(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }
struct D2GameStrc;
struct D2UnitStrc;
int sub_00000001403989A0(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int, int, int, int, int);   // 0x00000001403989A0
static __forceinline void Call_sub_00000001403989A0(void* a0, void* a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) { sub_00000001403989A0((D2GameStrc*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, a3, a4, a5, a6, a7, a8, a9); }
static __forceinline UNIT* SUNIT_GetOwner(D2GameStrc* a0, UNIT* a1) { return (UNIT*)dbg_140C99D50::SUNIT_GetOwner((void*)a0, (void*)a1); }

// 0x000000014039FD60
int sub_000000014039FD60(D2GameStrc* pArg1, UNIT* pArg2, UNIT* pArg3)
{
    int nLocal1 = UNITS_GetUnitClassId(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Missiles\\MissMode.cpp", 0xCED);
    unsigned char nLocal2 = pArg1->nDataSet;
    Record_1400C5F30* pLocal3 = sub_00000001400C5F30(nLocal2, nLocal1);
    if (!pLocal3 || pLocal3->an46[0] < 0)
        return 3;
    if (!pArg3)
        pArg3 = pArg2;
    int nLocal4 = pLocal3->an70[2];
    int nLocal5 = pLocal3->an70[1];
    int nLocal6 = pLocal3->an70[0];
    int nLocal7 = GetUnitCastId(pArg2);
    int nLocal8 = sub_0000000140AF0030(pArg2);
    int nLocal9 = sub_0000000140AF0260(pArg2);
    int nLocal10 = pLocal3->an46[0];
    UNIT* pLocal11 = SUNIT_GetOwner(pArg1, pArg2);
    Call_sub_00000001403989A0(pArg1, pLocal11, pArg3, nLocal10, nLocal9, nLocal8, nLocal7, nLocal6, nLocal5, nLocal4);
    return 3;
}
