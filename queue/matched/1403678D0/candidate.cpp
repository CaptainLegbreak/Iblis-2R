// The Debug build's source for this function (Iblis-2R-Debug 0x140BFBE70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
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
namespace dbg_1409148A0 {
struct Object_1409148A0;
struct Object_1409148A0_1;
struct Object_1409148A0_1
{
    int _unk0x00[1];
};
struct Object_1409148A0
{
    char _unk0x00[0x48];
    Object_1409148A0_1 a48[6];
    int n60;                            // 0x60
};

extern "C" void* memset(void*, int, unsigned long long);

static __forceinline void* sub_00000001409148A0(Object_1409148A0* pArg1)
{
    pArg1->n60 = 0;
    return memset(&pArg1->a48[0], 0, 24);
}

}
namespace dbg_140914970 {
struct Object_140914970;
struct Object_140914970
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

static __forceinline void sub_0000000140914970(Object_140914970* pArg1, int nArg2, int nArg3)
{
    pArg1->n0C = nArg3;
    pArg1->n08 = nArg2;
}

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
namespace dbg_1409165B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409165B0;
struct Object_1409165B0
{
    char _unk0x00[0x28];
    int n28;                            // 0x28
};

static __forceinline void sub_00000001409165B0(void* hStatsList, int nArg2)
{
    D2_ASSERT(hStatsList);
    Object_1409165B0* pLocal1 = (Object_1409165B0*)hStatsList;
    pLocal1->n28 = nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140916670 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140916670;
struct Object_140916670
{
    char _unk0x00[0x2C];
    int n2C;                            // 0x2C
};

static __forceinline void sub_0000000140916670(void* hStatsList, int nArg2)
{
    D2_ASSERT(hStatsList);
    Object_140916670* pLocal1 = (Object_140916670*)hStatsList;
    pLocal1->n2C = nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F5D10 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;

struct UNIT
{
    unsigned char pad0[0x100];
    D2SkillListStrc* pSkills;
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->pSkills;
}
#undef BC_ASSERT
}
namespace dbg_1409DDB30 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;
struct Object_1409DDB30;
struct UNIT;
struct Object_1409DDB30
{
    short* p00;                             // 0x00
    Object_1409DDB30* p08;                  // 0x08
    char _unk0x10[0x30];
    int n40;                                // 0x40
    char _unk0x44[0x8];
    int n4C;                                // 0x4C
    char _unk0x50[0x4];
    int n54;                                // 0x54
};
struct D2SkillListStrc
{
    Object_1409DDB30* p00;                  // 0x00
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* a0) { return (D2SkillListStrc*)dbg_1409F5D10::UNITS_GetSkillList((dbg_1409F5D10::UNIT*)a0); }

static __forceinline void* sub_00000001409DDB30(UNIT* pArg1, int nArg2, unsigned char nArg3)
{
    D2SkillListStrc* ptInfo = UNITS_GetSkillList(pArg1);
    BC_ASSERT(ptInfo);
    if (!ptInfo)
        return nullptr;
    Object_1409DDB30* pLocal1 = ptInfo->p00;
    if (!pLocal1)
        return nullptr;
    Object_1409DDB30* pLocal2 = nullptr;
    while (pLocal1)
    {
        if (*pLocal1->p00 == nArg2 && (nArg3 || pLocal1->n54 == 0))
        {
            if (!pLocal2)
                pLocal2 = pLocal1;
            else if (pLocal1->n4C == -1)
                pLocal2 = pLocal1;
            else if (pLocal2->n4C != -1 && pLocal1->n40 > pLocal2->n40)
                pLocal2 = pLocal1;
        }
        pLocal1 = pLocal1->p08;
    }
    return pLocal2;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A80 {
static __forceinline void* sub_00000001409DDB30(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409DDB30::sub_00000001409DDB30((dbg_1409DDB30::UNIT*)a0, a1, (unsigned char)a2); }

static __forceinline void* sub_00000001409D4A80(void* pArg1, int nArg2, unsigned char nArg3)
{
    return sub_00000001409DDB30(pArg1, nArg2, nArg3);
}

}
namespace dbg_140680250 {
static __forceinline int DataTablesGetNumPlayerClass(unsigned char nArg1)
{
    return 8;
}

}
namespace dbg_140949DB0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_140949DB0
{
    char aData[0x24];
};
struct Vector_140949DB0
{
    Element_140949DB0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140949DB0& operator[](unsigned long long n);
};

__forceinline Element_140949DB0& Vector_140949DB0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140924C10 {
struct D2DataTablesStrc;
struct Object_140949DB0;
struct Object_140924C10;
struct Object_140924C10
{
    char _unk0x00[0x14E0];
    unsigned char n14E0;                // 0x14E0
};

static __forceinline int DataTablesGetNumPlayerClass(unsigned char a0) { return dbg_140680250::DataTablesGetNumPlayerClass((unsigned char)a0); }
static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140949DB0(Object_140949DB0* a0, unsigned long long a1) { return (void*)&((dbg_140949DB0::Vector_140949DB0*)a0)->operator[]((unsigned long long)a1); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int DATATBLS_GetMaxLevel(unsigned char nArg1, int nArg2)
{
    nArg2 >= 0 && nArg2 < DataTablesGetNumPlayerClass(nArg1) || (_wassert(L"nClass >= 0 && nClass < DataTablesGetNumPlayerClass(ver)", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 594), 0);
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumPlayerClass(nArg1))
    {
        nArg2 = 0;
    }
    void* pLocal1 = &((Object_140924C10*)DataTablesGetInstance(nArg1))->n14E0;
    return ((int*)sub_0000000140949DB0((Object_140949DB0*)pLocal1, 0))[nArg2];
}
#undef _wassert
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
namespace dbg_1409D5AE0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409D5AE0;
struct UNIT;
struct Object_1409D5AE0
{
    char _unk0x00[0x40];
    int n40;                                // 0x40
    char _unk0x44[0x8];
    int n4C;                                // 0x4C
};

static __forceinline int sub_0000000140924C10(unsigned char a0, int a1) { return dbg_140924C10::DATATBLS_GetMaxLevel((unsigned char)a0, a1); }
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0*, Entry_14024AAB0*, int);   // 0x000000014024B130
static __forceinline int Call_SKILLS_GetBonusSkillLevel(void* a0, void* a1, unsigned char a2) { return (int)SKILLS_GetBonusSkillLevel((Game_14024AAB0*)a0, (Entry_14024AAB0*)a1, (int)a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

static __forceinline int SkillsGetLevel(UNIT* hUnit, Object_1409D5AE0* pArg2, int nArg3, unsigned char nArg4)
{
    D2_ASSERT(hUnit);
    if (!hUnit || !pArg2)
        return 0;
    Object_1409D5AE0* pLocal1 = pArg2;
    int nLocal2 = pLocal1->n40;
    if (nArg3 != 0 && pLocal1->n4C == -1)
        nLocal2 += Call_SKILLS_GetBonusSkillLevel(hUnit, pLocal1, nArg4);
    nLocal2 = (nLocal2 > 0 ? nLocal2 : 0) < sub_0000000140924C10(UnitGetGameVersion((UNIT const*)hUnit), 0) ? nLocal2 > 0 ? nLocal2 : 0 : sub_0000000140924C10(UnitGetGameVersion((UNIT const*)hUnit), 0);
    return nLocal2;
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
namespace dbg_1409F65C0 {
struct Object_1409F65C0;
struct Object_1409F65C0
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline void sub_00000001409F65C0(Object_1409F65C0* pArg1, int nArg2)
{
    if (!pArg1)
        return;
    pArg1->n12C = nArg2;
}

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
namespace dbg_140B99640 {
struct Object_140B99640;
struct Object_140B99640
{
    char _unk0x00[0x16C];
    int n16C;                           // 0x16C
};

static __forceinline int GameGetNextCastId(Object_140B99640* pArg1)
{
    if (!pArg1)
    {
        return -1;
    }
    int nLocal1 = pArg1->n16C + 1;
    if (nLocal1 == 0x7FFFFFFF)
    {
        nLocal1 = 1;
    }
    pArg1->n16C = nLocal1;
    return nLocal1;
}

}
struct D2GameStrc;
struct D2SkillsTxt;
struct D2StatListStrc;
struct D2UnitStrc;
struct Object_140914970;
struct Object_140914A40;
struct Object_1409D5AE0;
struct Object_1409F65C0;
struct UNIT;
struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char an24[1];                  // 0x24
    char _unk0x25[0x7B];
    short nA0;                              // 0xA0
};
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
struct D2UnitStrc;
struct D2StatListStrc;
void Merge(D2UnitStrc*, D2StatListStrc*, int);   // 0x000000014020DFF0
static __forceinline void Call_Merge(void* a0, void* a1, int a2) { Merge((D2UnitStrc*)a0, (D2StatListStrc*)a1, a2); }
struct Entry_14020EC20;
struct Unit_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20*, int);   // 0x000000014020EC20
static __forceinline D2StatListStrc* Call_sub_000000014020EC20(D2UnitStrc* a0, int a1) { return (D2StatListStrc*)sub_000000014020EC20((Unit_14020EC20*)a0, a1); }
struct StatListStrc_14020D7D0;
StatListStrc_14020D7D0* sub_000000014020D7D0(int, int, int, int);   // 0x000000014020D7D0
static __forceinline void* Call_sub_000000014020D7D0(int a0, int a1, int a2, int a3) { return (void*)sub_000000014020D7D0(a0, a1, a2, a3); }
static __forceinline void* sub_00000001409148A0(void* a0) { return (void*)dbg_1409148A0::sub_00000001409148A0((dbg_1409148A0::Object_1409148A0*)a0); }
static __forceinline void sub_0000000140914970(Object_140914970* a0, int a1, int a2) { dbg_140914970::sub_0000000140914970((dbg_140914970::Object_140914970*)a0, a1, a2); }
static __forceinline void sub_0000000140914A40(Object_140914A40* a0, int a1) { dbg_140914A40::sub_0000000140914A40((dbg_140914A40::Object_140914A40*)a0, a1); }
struct StatList;
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short);   // 0x000000014020E3E0
static __forceinline void Call_STATLIST_SetStatValue(unsigned char a0, void* a1, int a2, int a3, unsigned short a4) { STATLIST_SetStatValue((unsigned char)a0, (StatList*)a1, a2, a3, (unsigned short)a4); }
static __forceinline void sub_00000001409165B0(void* a0, int a1) { dbg_1409165B0::sub_00000001409165B0((void*)a0, a1); }
static __forceinline void sub_0000000140916670(void* a0, int a1) { dbg_140916670::sub_0000000140916670((void*)a0, a1); }
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc*, int, int);   // 0x00000001402554A0
static __forceinline void Call_sub_00000001402554A0(void* a0, int a1, int a2) { sub_00000001402554A0((D2UnitStrc*)a0, a1, a2); }
static __forceinline void* sub_00000001409D4A80(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409D4A80::sub_00000001409D4A80((void*)a0, a1, (unsigned char)a2); }
static __forceinline int SkillsGetLevel(UNIT* a0, Object_1409D5AE0* a1, int a2, unsigned char a3) { return dbg_1409D5AE0::SkillsGetLevel((dbg_1409D5AE0::UNIT*)a0, (dbg_1409D5AE0::Object_1409D5AE0*)a1, a2, (unsigned char)a3); }
static __forceinline void UNITS_SetFlag(UNIT* a0, int a1, int a2) { dbg_1409F3AA0::UNITS_SetFlag((dbg_1409F3AA0::UNIT*)a0, a1, a2); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline void sub_00000001409F65C0(Object_1409F65C0* a0, int a1) { dbg_1409F65C0::sub_00000001409F65C0((dbg_1409F65C0::Object_1409F65C0*)a0, a1); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140B99640(void* a0) { return dbg_140B99640::GameGetNextCastId((dbg_140B99640::Object_140B99640*)a0); }
int sub_00000001403660C0(void*, void*, int, int, int, int, int);   // 0x00000001403660C0
// iblis: differs the debug build's source gives it this prototype
struct Game;
struct Unit;
int sub_0000000140366D80(Game*, Unit*, int, int, int, int);   // 0x0000000140366D80
static __forceinline int Call_sub_0000000140366D80(D2GameStrc* a0, UNIT* a1, int a2, int a3, int a4, int a5) { return (int)sub_0000000140366D80((Game*)a0, (Unit*)a1, a2, a3, a4, a5); }

// 0x00000001403678D0
void sub_00000001403678D0(D2GameStrc* pArg1, UNIT* pArg2, int nArg3)
{
    D2SkillsTxt* pLocal1 = (D2SkillsTxt*)Call_sub_0000000140067390(pArg1->nDataSet, nArg3);
    if (!pLocal1)
        return;
    if (!(pLocal1->an24[0] & g_dwBitMasks[5]))
        return;
    if (pLocal1->nA0 < 0 || pLocal1->nA0 >= DataTablesGetNumStates(pArg1->nDataSet))
        return;
    Object_1409D5AE0* pLocal2 = (Object_1409D5AE0*)sub_00000001409D4A80(pArg2, nArg3, 0);
    if (!pLocal2)
        return;
    int nLocal3 = SkillsGetLevel(pArg2, pLocal2, 1, 0);
    if (nLocal3 <= 0)
        return;
    int nLocal4 = sub_0000000140B99640(pArg1);
    if (pLocal1->an24[1] & g_dwBitMasks[7])
    {
        int nLocal5 = GetUnitCastId(pArg2);
        sub_00000001409F65C0((Object_1409F65C0*)pArg2, nLocal4);
        UNITS_SetFlag(pArg2, 0x20000000, 1);
        sub_00000001403660C0(pArg1, pArg2, nArg3, nLocal3, 1, 1, 0);
        UNITS_SetFlag(pArg2, 0x20000000, 0);
        sub_00000001409F65C0((Object_1409F65C0*)pArg2, nLocal5);
    }
    else
    {
        D2StatListStrc* pLocal6 = Call_sub_000000014020EC20((D2UnitStrc*)pArg2, pLocal1->nA0);
        if (!pLocal6)
        {
            int nLocal7 = UnitGetIdEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Skills\\Skills.cpp", 0xEDC);
            int nLocal8 = UnitGetType(pArg2);
            pLocal6 = (D2StatListStrc*)Call_sub_000000014020D7D0(0, 0, nLocal8, nLocal7);
        }
        if (pLocal6)
        {
            int nLocal9 = UnitGetIdEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Skills\\Skills.cpp", 0xEE4);
            int nLocal10 = UnitGetType(pArg2);
            sub_0000000140914970((Object_140914970*)pLocal6, nLocal10, nLocal9);
            sub_00000001409148A0(pLocal6);
            sub_0000000140914A40((Object_140914A40*)pLocal6, pLocal1->nA0);
            sub_00000001409165B0(pLocal6, nArg3);
            sub_0000000140916670(pLocal6, nLocal3);
            Call_Merge(pArg2, pLocal6, 1);
            Call_sub_00000001402554A0(pArg2, pLocal1->nA0, 1);
            Call_STATLIST_SetStatValue(pArg1->nDataSet, pLocal6, 350, nArg3, 0);
            Call_STATLIST_SetStatValue(pArg1->nDataSet, pLocal6, 351, nLocal3, 0);
            Call_STATLIST_SetStatValue(pArg1->nDataSet, pLocal6, 202, nLocal4, 0);
        }
    }
    Call_sub_0000000140366D80(pArg1, pArg2, nArg3, nLocal3, nLocal4, 1);
}
