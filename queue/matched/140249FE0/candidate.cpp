// The Debug build's source for this function (Iblis-2R-Debug 0x1409D8BF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_140919B40 {
#define BC_ASSERT(...) ((void)0)
struct Object_140919B40;
struct Object_140919B40_1;
struct Object_140919B40_1
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40_1* p68;                // 0x68
};
struct Object_140919B40
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40* p68;                  // 0x68
    char _unk0x70[0x20];
    Object_140919B40* p90;                  // 0x90
    Object_140919B40_1* p98;                // 0x98
};

static __forceinline void* sub_0000000140919B40(Object_140919B40* pArg1, int dwState)
{
    if (!pArg1)
        return nullptr;
    D2_ASSERT(dwState);
    if (dwState == 0)
        return nullptr;
    if (pArg1->n1C & 0x80000000)
    {
        Object_140919B40* pLocal1 = pArg1;
        pLocal1 = pLocal1->p90;
        while (pLocal1)
        {
            if (pLocal1->n20 == dwState)
                return pLocal1;
            pLocal1 = pLocal1->p68;
        }
    }
    if (!(pArg1->n1C & 0x80000000))
        return nullptr;
    Object_140919B40_1* pLocal2 = pArg1->p98;
    while (pLocal2)
    {
        if (pLocal2->n20 == dwState)
            return pLocal2;
        pLocal2 = pLocal2->p68;
    }
    return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
}
#undef BC_ASSERT
}
namespace dbg_140911C30 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2UnitStrc;
struct UNIT;
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};

static __forceinline void* sub_0000000140919B40(void* a0, int a1) { return (void*)dbg_140919B40::sub_0000000140919B40((dbg_140919B40::Object_140919B40*)a0, a1); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* hUnit, int nArg2)
{
    D2_ASSERT(hUnit);
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx((UNIT*)hUnit);
    if (!pLocal1)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
        return nullptr;
    return (D2StatListStrc*)sub_0000000140919B40(pLocal1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140914A40 {
struct Object_140914A40;
struct Object_140914A40
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
};

static __forceinline void sub_0000000140914A40(Object_140914A40* pArg1, int nArg2)
{
    if (!pArg1)
        return;
    Object_140914A40* pLocal1 = pArg1;
    pLocal1->n20 = nArg2;
}

}
namespace dbg_140915950 {
struct Object_140915950;
struct Object_140915950
{
    char _unk0x00[0x80];
    void* p80;                              // 0x80
};

static __forceinline void sub_0000000140915950(Object_140915950* pArg1, void* pArg2)
{
    if (!pArg1)
        return;
    Object_140915950* pLocal1 = pArg1;
    pLocal1->p80 = pArg2;
}

}
namespace dbg_1409149A0 {
struct Object_1409149A0;
struct Object_1409149A0
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x4];
    float f24;                              // 0x24
};

static __forceinline void sub_00000001409149A0(Object_1409149A0* pArg1, int nArg2)
{
    if (!pArg1)
        return;
    Object_1409149A0* pLocal1 = pArg1;
    if (nArg2 > 0)
        pLocal1->n1C |= 2;
    pLocal1->f24 = (float)nArg2;
}

}
namespace dbg_1409164B0 {
static __forceinline void sub_00000001409149A0(void* a0, unsigned int a1) { dbg_1409149A0::sub_00000001409149A0((dbg_1409149A0::Object_1409149A0*)a0, (int)a1); }

static __forceinline void sub_00000001409164B0(void* pArg1, int nArg2)
{
    sub_00000001409149A0(pArg1, nArg2);
}

}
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
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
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
namespace dbg_140573F50 {
struct D2DataTablesStrc;
struct Object_140573F50;
struct Object_140573F50
{
    char _unk0x00[0x290];
    unsigned char n290;                     // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStates(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001405780A0(&((Object_140573F50*)DATATBLS_GetDataTables(nArg1))->n290));
}

}
namespace dbg_140913DE0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct UNIT;
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0xAD0];
    unsigned char nAF0;                     // 0xAF0
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline void* sub_0000000140913DE0(UNIT* hUnit)
{
    if (!hUnit)
        return nullptr;
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx(hUnit);
    if (!pLocal1)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
        return nullptr;
    return &pLocal1->nAF0;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D4040 {
struct D2DataTablesStrc;
struct Object_1409D4040;
struct Object_1409D4040_1;
struct Object_1409D4040
{
    char _unk0x00[0x1F];
    unsigned char n1F;                  // 0x1F
};
struct Object_1409D4040_1
{
    char _unk0x00[0x290];
    unsigned char n290;                 // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStateBlocks(unsigned char nArg1)
{
    return sub_0000000140382210((void*)((unsigned long long)(&((Object_1409D4040*)sub_00000001405780A0(&((Object_1409D4040_1*)DATATBLS_GetDataTables(nArg1))->n290))->n1F) / 32));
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
namespace dbg_1409D33A0 {
struct UNIT;

static __forceinline void* sub_0000000140913DE0(void* a0) { return (void*)dbg_140913DE0::sub_0000000140913DE0((dbg_140913DE0::UNIT*)a0); }
static __forceinline int DataTablesGetNumStateBlocks(unsigned char a0) { return dbg_1409D4040::DataTablesGetNumStateBlocks((unsigned char)a0); }

static __forceinline int sub_00000001409D33A0(UNIT* pArg1, int* pArg2)
{
    int* pLocal1 = (int*)sub_0000000140913DE0(pArg1);
    if (!pLocal1)
        return 0;
    for (int nLocal2 = 0; nLocal2 < DataTablesGetNumStateBlocks((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)); ++nLocal2)
    {
        if (pLocal1[nLocal2] & pArg2[nLocal2])
            return 1;
    }
    return 0;
}

}
namespace dbg_1409D3170 {
#define BC_ASSERT(...) ((void)0)
enum
{
    NUM_STATEFLAGS = 43,
};
struct D2DataTablesStrc;
struct UNIT;
struct D2DataTablesStrc
{
    char _unk0x00[0x2C8];
    void* ap2C8[1];                         // 0x2C8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int sub_00000001409D33A0(void* a0, void* a1) { return dbg_1409D33A0::sub_00000001409D33A0((dbg_1409D33A0::UNIT*)a0, (int*)a1); }

static __forceinline int sub_00000001409D3170(UNIT* hUnit, int nStateFlag)
{
    if (!hUnit)
        return 0;
    D2_ASSERT(nStateFlag > 0 && nStateFlag < NUM_STATEFLAGS);
    if (nStateFlag < 0 || nStateFlag >= 43)
        return 0;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet));
    return sub_00000001409D33A0(hUnit, pLocal1->ap2C8[nStateFlag]);
}
#undef BC_ASSERT
}
namespace dbg_1409F3AA0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline void UNITS_SetFlag(UNIT* hUnit, int nFlag, int bSet)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return;
    }

    if (bSet)
    {
        hUnit->dwFlags |= nFlag;
    }
    else
    {
        hUnit->dwFlags &= ~nFlag;
    }
}
#undef BC_ASSERT
}
namespace dbg_140913940 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct UNIT;
struct Object_140913940;
struct Object_140913940_1;
struct Object_140913940_2;
struct Object_140913940_3;
struct Object_140913940
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
    char _unk0x20[0xAD0];
    int aAF0[1];
};
struct Object_140913940_1
{
    int _unk0x00[1];
};
struct Object_140913940_2
{
    int n00;                            // 0x00
};
struct Object_140913940_3
{
    char _unk0x00[0x10];
    unsigned char a10[1];
};

extern char g_00000001460164C0[];
static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
struct Record_140180910;
Record_140180910* sub_0000000140180910(unsigned char, int);   // 0x0000000140180910
static __forceinline void* Call_sub_0000000140180910(unsigned char a0, int a1) { return (void*)sub_0000000140180910((unsigned char)a0, a1); }
static __forceinline int sub_00000001409D3170(UNIT* a0, int a1) { return dbg_1409D3170::sub_00000001409D3170((dbg_1409D3170::UNIT*)a0, a1); }
static __forceinline void UNITS_SetFlag(UNIT* a0, int a1, int a2) { dbg_1409F3AA0::UNITS_SetFlag((dbg_1409F3AA0::UNIT*)a0, a1, a2); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline void sub_0000000140913940(void* hUnit, int nState, int nArg3)
{
    if (!hUnit)
    {
        return;
    }
    Object_140913940* pLocal1 = (Object_140913940*)UNITS_GetStatListEx((UNIT*)hUnit);
    if (!pLocal1)
    {
        return;
    }
    D2_ASSERT(nState);
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
    {
        return;
    }
    if (nState < 0 || nState >= 511)
    {
        return;
    }
    int nLocal2 = pLocal1->aAF0[nState >> 5] & (int)g_dwBitMasks[nState & 31];
    if (nArg3)
    {
        pLocal1->aAF0[nState >> 5] |= (int)g_dwBitMasks[nState & 31];
    }
    else
    {
        pLocal1->aAF0[nState >> 5] &= ((int*)g_00000001460164C0)[nState & 31];
    }
    if ((!nLocal2 && nArg3) || (nLocal2 && !nArg3))
    {
        unsigned char nLocal3 = (!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet);
        int nLocal4 = (int)g_dwBitMasks[nState & 31];
        Object_140913940_2* pLocal5 = (Object_140913940_2*)((int*)(&pLocal1->aAF0[(DataTablesGetNumStates(nLocal3) + 31) / 32]) + (nState >> 5));
        int nLocal6 = pLocal5->n00;
        pLocal5->n00 = nLocal6 | nLocal4;
        Object_140913940_3* pLocal7 = (Object_140913940_3*)Call_sub_0000000140180910(nLocal3, nState);
        if (!pLocal7)
        {
            return;
        }
        if (nArg3 && pLocal7->a10[2] & (int)g_dwBitMasks[1])
        {
            UNITS_SetFlag((UNIT*)hUnit, 8, 1);
            return;
        }
        if (!nArg3 && pLocal7->a10[2] & (int)g_dwBitMasks[1] && !sub_00000001409D3170((UNIT*)hUnit, 17))
        {
            UNITS_SetFlag((UNIT*)hUnit, 8, 0);
        }
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D1BD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline void sub_0000000140913940(void* a0, int a1, int a2) { dbg_140913940::sub_0000000140913940((void*)a0, a1, a2); }
struct D2UnitStrc;
void sub_0000000140262540(D2UnitStrc*);   // 0x0000000140262540
static __forceinline void Call_sub_0000000140262540(UNIT* a0) { sub_0000000140262540((D2UnitStrc*)a0); }

static __forceinline void SKILLS_GetPassiveState(void* pArg1, int nArg2, int nArg3)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)), "nShift >= 0 && nShift < DataTablesGetNumStates((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)))
    {
        return;
    }
    sub_0000000140913940(pArg1, nArg2, nArg3);
    Call_sub_0000000140262540((UNIT*)pArg1);
}
#undef BC_ASSERT_TEXT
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
struct D2StatListStrc;
struct D2UnitStrc;
struct Object_140914A40;
struct Object_140915950;
struct UNIT;

struct D2UnitStrc;
struct D2StatListStrc;
void Merge(D2UnitStrc*, D2StatListStrc*, int);   // 0x000000014020DFF0
static __forceinline void Call_Merge(void* a0, void* a1, int a2) { Merge((D2UnitStrc*)a0, (D2StatListStrc*)a1, a2); }
static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* a0, int a1) { return (D2StatListStrc*)dbg_140911C30::STATLIST_GetStatListFromUnitAndState((dbg_140911C30::D2UnitStrc*)a0, a1); }
struct StatListStrc_14020D7D0;
StatListStrc_14020D7D0* sub_000000014020D7D0(int, int, int, int);   // 0x000000014020D7D0
static __forceinline void* Call_sub_000000014020D7D0(int a0, int a1, int a2, int a3) { return (void*)sub_000000014020D7D0(a0, a1, a2, a3); }
static __forceinline void sub_0000000140914A40(Object_140914A40* a0, int a1) { dbg_140914A40::sub_0000000140914A40((dbg_140914A40::Object_140914A40*)a0, a1); }
static __forceinline void sub_0000000140915950(Object_140915950* a0, void* a1) { dbg_140915950::sub_0000000140915950((dbg_140915950::Object_140915950*)a0, (void*)a1); }
static __forceinline void sub_00000001409164B0(void* a0, int a1) { dbg_1409164B0::sub_00000001409164B0((void*)a0, a1); }
static __forceinline void STATES_ToggleState(void* a0, int a1, int a2) { dbg_1409D1BD0::SKILLS_GetPassiveState((void*)a0, a1, a2); }
void sub_00000001400AE520(unsigned char, void*, int, void*);   // 0x00000001400AE520
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }

// 0x0000000140249FE0
unsigned char sub_0000000140249FE0(UNIT* pArg1, int nArg2)
{
    if (nArg2 == 0 || UnitGetType(pArg1))
        return 0;
    D2StatListStrc* pLocal1 = STATLIST_GetStatListFromUnitAndState((D2UnitStrc*)pArg1, 121);
    if (!pLocal1)
    {
        int nLocal2 = UnitGetIdEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Skills\\Skills.cpp", 0x833);
        int nLocal3 = UnitGetType(pArg1);
        pLocal1 = (D2StatListStrc*)Call_sub_000000014020D7D0(2, nArg2, nLocal3, nLocal2);
        if (!pLocal1)
            return 0;
        sub_0000000140914A40((Object_140914A40*)pLocal1, 121);
        sub_0000000140915950((Object_140915950*)pLocal1, (void*)sub_00000001400AE520);
        Call_Merge(pArg1, pLocal1, 1);
        STATES_ToggleState(pArg1, 121, 1);
    }
    sub_00000001409164B0(pLocal1, nArg2);
    return 1;
}
