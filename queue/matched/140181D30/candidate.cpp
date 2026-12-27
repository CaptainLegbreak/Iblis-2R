// The Debug build's source for this function (Iblis-2R-Debug 0x140708BC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409F3A00 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F3A00;
struct Object_1409F3A00
{
    char _unk0x00[0x124];
    int n124;                               // 0x124
};

static __forceinline void sub_00000001409F3A00(void* hUnit, int nArg2, int nArg3)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return;
    if (nArg3 != 0)
    {
        ((Object_1409F3A00*)hUnit)->n124 |= nArg2;
        return;
    }
    ((Object_1409F3A00*)hUnit)->n124 &= ~nArg2;
}
#undef BC_ASSERT
}
namespace dbg_1409F4490 {
struct UNIT;

static __forceinline void sub_00000001409F3A00(void* a0, int a1, int a2) { dbg_1409F3A00::sub_00000001409F3A00((void*)a0, a1, a2); }

static __forceinline void UNITS_SetUnitFlag40(UNIT* pArg1, int nArg2)
{
    sub_00000001409F3A00(pArg1, 64, nArg2);
}

}
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline unsigned int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
}

}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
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
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140A42620 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline int Call_sub_0000000140214DE0(unsigned char a0, int a1) { char* p = (char*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); if (!p) FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1); return *(short*)(p + 0x12E); }

static __forceinline int ITEMSGetType(void* hItem)
{
    BC_ASSERT(hItem);
    if (UnitGetType((UNIT*)hItem) != 4)
    {
        return 0;
    }
    return Call_sub_0000000140214DE0((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), (!hItem ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)hItem)->dwClassId));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A43BA0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemsTxt;
struct UNIT;
struct D2ItemsTxt
{
    char _unk0x00[0x102];
    unsigned short n102;                    // 0x102
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned int);   // 0x0000000140214DE0
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int ITEMS_GetMissileType(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return -1;
    D2ItemsTxt* pLocal3 = Call_sub_0000000140214DE0((!hItem ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hItem)->nDataSet), (!hItem ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)hItem)->dwClassId));
    return pLocal3->n102;
}
#undef BC_ASSERT
}
struct UNIT;

struct D2UnitStrc;
D2UnitStrc* sub_0000000140111390(D2UnitStrc*, int, int, int, int, int, int, int, int, int);   // 0x0000000140111390
static __forceinline void* Call_sub_0000000140111390(void* a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) { return (void*)sub_0000000140111390((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
struct D2UnitStrc;
int sub_0000000140180A70(D2UnitStrc*, int*, int*);   // 0x0000000140180A70
static __forceinline int Call_sub_0000000140180A70(UNIT* a0, int* a1, int* a2) { return (int)sub_0000000140180A70((D2UnitStrc*)a0, (int*)a1, (int*)a2); }
struct D2UnitStrc;
D2UnitStrc* sub_0000000140180B80(D2UnitStrc*, int, int, int, int);   // 0x0000000140180B80
static __forceinline void* Call_sub_0000000140180B80(UNIT* a0, int a1, int a2, int a3, int a4) { return (void*)sub_0000000140180B80((D2UnitStrc*)a0, a1, a2, a3, a4); }
static __forceinline void UNITS_SetUnitFlag40(UNIT* a0, int a1) { dbg_1409F4490::UNITS_SetUnitFlag40((dbg_1409F4490::UNIT*)a0, a1); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
struct Unit;
Unit* PLAYER_GetWeaponForSkill(Unit*);   // 0x000000014023B720
static __forceinline UNIT* Call_PLAYER_GetWeaponForSkill(UNIT* a0) { return (UNIT*)PLAYER_GetWeaponForSkill((Unit*)a0); }
static __forceinline int ITEMSGetType(void* a0) { return dbg_140A42620::ITEMSGetType((void*)a0); }
static __forceinline int ITEMS_GetMissileType(UNIT* a0) { return dbg_140A43BA0::ITEMS_GetMissileType((dbg_140A43BA0::UNIT*)a0); }

// 0x0000000140181D30
int SKILLS_ThrowWeapon(UNIT* pArg1, int nArg2, int nArg3)
{
    UNITS_SetUnitFlag40(pArg1, 1);
    UNIT* pLocal1 = Call_PLAYER_GetWeaponForSkill(pArg1);
    if (!pLocal1)
        return 0;
    int nLocal2 = ITEMS_GetMissileType(pLocal1);
    if (ITEMSGetType(pLocal1) == 38)
    {
        int nLocal3;
        int nLocal4;
        Call_sub_0000000140180A70(pArg1, &nLocal3, &nLocal4);
        int nLocal5 = GetUnitCastId(pArg1);
        int nLocal6 = nLocal4;
        int nLocal7 = nLocal3;
        Call_sub_0000000140111390(pArg1, nLocal2, 0, 0, nLocal7, nLocal6, nArg2, 1, nLocal5, 0);
    }
    else
        Call_sub_0000000140180B80(pArg1, nLocal2, nArg2, 1, GetUnitCastId(pArg1));
    return 1;
}
