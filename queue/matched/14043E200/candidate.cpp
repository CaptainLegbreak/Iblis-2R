// The Debug build's source for this function (Iblis-2R-Debug 0x140EF5AA0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140512830 {
static __forceinline long long sub_0000000140512830(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_14069E2F0 {
struct D2DataTablesStrc;
struct Object_14069E2F0;
struct Object_14069E2F0
{
    char _unk0x00[0x12D8];
    unsigned char n12D8;                    // 0x12D8
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_0000000140512830(void* a0) { return (void*)(unsigned long long)dbg_140512830::sub_0000000140512830((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumPetTypes(unsigned char nArg1)
{
    return sub_0000000140382210(sub_0000000140512830(&((Object_14069E2F0*)DATATBLS_GetDataTables(nArg1))->n12D8));
}

}
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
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
struct D2SkillsTxt;
struct UNIT;
struct Object_140EF5AA0;
struct Object_140EF5AA0_1;
struct Object_140EF5AA0
{
    char _unk0x00[0x106];
    unsigned char n106;                 // 0x106
};
struct Object_140EF5AA0_1
{
    char _unk0x00[0x110];
    short n110;                         // 0x110
    char n112;                          // 0x112
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int DataTablesGetNumPetTypes(unsigned char a0) { return dbg_14069E2F0::DataTablesGetNumPetTypes((unsigned char)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
struct D2UnitStrc;
int sub_00000001403188F0(D2UnitStrc*, int);   // 0x00000001403188F0
static __forceinline int Call_sub_00000001403188F0(UNIT* a0, int a1) { return (int)sub_00000001403188F0((D2UnitStrc*)a0, a1); }

// 0x000000014043E200
int sub_000000014043E200(Object_140EF5AA0* pArg1, void* pArg2, void* pArg3, int nArg4)
{
    Object_140EF5AA0_1* pLocal1 = (Object_140EF5AA0_1*)Call_sub_0000000140067390(pArg1->n106, nArg4);
    if (!pLocal1)
    {
        return 0;
    }
    if (!pLocal1->n110)
    {
        return 1;
    }
    if (pLocal1->n110 == (unsigned short)(!pArg3 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg3)->dwClassId))
    {
        return 0;
    }
    int nLocal2 = pLocal1->n112;
    if (nLocal2 < 0 || nLocal2 >= DataTablesGetNumPetTypes(pArg1->n106))
    {
        return 1;
    }
    if (!pArg2)
    {
        return 1;
    }
    int nLocal3 = Call_sub_00000001403188F0((UNIT*)pArg2, UnitGetIdEx((UNIT*)pArg3, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiThink4.cpp", 0xAB2));
    if (nLocal3 == nLocal2)
    {
        return 0;
    }
    return 1;
}
