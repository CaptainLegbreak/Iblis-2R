// The Debug build's source for this function (Iblis-2R-Debug 0x140BF2BC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_140340C30 {
static __forceinline int sub_0000000140340C30(int* pArg1)
{
    return *pArg1 < 0 ? -1 : 1;
}

}
namespace dbg_1403823D0 {
static __forceinline int sub_00000001403823D0(void* pArg1)
{
    return 1;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140340C30(int* a0) { return dbg_140340C30::sub_0000000140340C30((int*)a0); }
static __forceinline int sub_00000001403823D0(void* a0) { return dbg_1403823D0::sub_00000001403823D0((void*)a0); }

static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14039A190 {
static __forceinline long long sub_000000014039A190(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_140949B90 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_140949B90
{
    char aData[0x10];
};
struct Array_140949B90
{
    Element_140949B90 m_data[4];
    Element_140949B90& operator[](unsigned long long n);
};

__forceinline Element_140949B90& Array_140949B90::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 4, "n < N", "n", sub_0000000140334FE0, n, 4);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140959A50 {
static __forceinline long long sub_0000000140959A50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
static __forceinline unsigned char sub_0000000140388CA0(unsigned char a0) { return (unsigned char)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline void* sub_0000000140949B90(void* a0, void* a1) { return (void*)&((dbg_140949B90::Array_140949B90*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140959A50(void* a0) { return (void*)(unsigned long long)dbg_140959A50::sub_0000000140959A50((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return (D2DataTablesStrc const*)sub_0000000140959A50(sub_0000000140949B90(g_aDataTables, (void*)(unsigned long long)(unsigned int)sub_0000000140388CA0(nArg1)));
}
#undef _wassert
}
namespace dbg_1404D4850 {
struct D2DataTablesStrc;
struct Object_1404D4850;
struct Object_1404D4850
{
    char _unk0x00[0x11B0];
    unsigned char n11B0;                    // 0x11B0
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014039A190(void* a0) { return (void*)(unsigned long long)dbg_14039A190::sub_000000014039A190((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumSkills(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014039A190(&((Object_1404D4850*)DATATBLS_GetDataTables(nArg1))->n11B0));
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

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    D2_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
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
namespace dbg_1409D6960 {
struct Object_1409D5AE0;
struct UNIT;

static __forceinline void* sub_00000001409D4A80(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409D4A80::sub_00000001409D4A80((void*)a0, a1, (unsigned char)a2); }
static __forceinline int SkillsGetLevel(UNIT* a0, Object_1409D5AE0* a1, int a2, unsigned char a3) { return dbg_1409D5AE0::SkillsGetLevel((dbg_1409D5AE0::UNIT*)a0, (dbg_1409D5AE0::Object_1409D5AE0*)a1, a2, (unsigned char)a3); }

static __forceinline int sub_00000001409D6960(void* pArg1, int nArg2)
{
    if (pArg1)
    {
        return SkillsGetLevel((UNIT*)pArg1, (Object_1409D5AE0*)sub_00000001409D4A80(pArg1, nArg2, 0), 1, 0);
    }
    return 0;
}

}
namespace dbg_140BFC420 {
struct Object_140BFC420;
struct Object_140BFC420
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};

struct D2UnitStrc;
int SKILLS_GetToHitFactor(D2UnitStrc*, int, int);   // 0x000000014024BD10
static __forceinline int Call_SKILLS_GetToHitFactor(void* a0, int a1, int a2) { return (int)SKILLS_GetToHitFactor((D2UnitStrc*)a0, a1, a2); }
static __forceinline int sub_00000001409D6960(void* a0, int a1) { return dbg_1409D6960::sub_00000001409D6960((void*)a0, a1); }
struct D2UnitStrc;
int SKILLS_GetMinPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024BF80
static __forceinline int Call_SKILLS_GetMinPhysDamage(unsigned char a0, void* a1, int a2, int a3, int a4) { return (int)SKILLS_GetMinPhysDamage((unsigned char)a0, (D2UnitStrc*)a1, a2, a3, a4); }
struct D2UnitStrc;
int SKILLS_GetMaxPhysDamage(unsigned char, D2UnitStrc*, int, int, int);   // 0x000000014024C1C0
static __forceinline int Call_SKILLS_GetMaxPhysDamage(unsigned char a0, void* a1, int a2, int a3, int a4) { return (int)SKILLS_GetMaxPhysDamage((unsigned char)a0, (D2UnitStrc*)a1, a2, a3, a4); }

static __forceinline void sub_0000000140BFC420(unsigned char nArg1, void* pArg2, void* pArg3, int nArg4, Object_140BFC420* pArg5)
{
    int nLocal1 = sub_00000001409D6960(pArg2, nArg4);
    pArg5->n00 = Call_SKILLS_GetMinPhysDamage(nArg1, pArg2, nArg4, nLocal1, 1) >> 8;
    pArg5->n04 = Call_SKILLS_GetMaxPhysDamage(nArg1, pArg2, nArg4, nLocal1, 1) >> 8;
    pArg5->n08 = Call_SKILLS_GetToHitFactor(pArg2, nArg4, nLocal1);
}

}
namespace dbg_140B95BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiControlStrc;
struct Object_140B95BA0;
struct UNIT;
struct Object_140B95BA0
{
    char _unk0x00[0x30];
    void* p30;                              // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140B95BA0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* hUnit)
{
    D2_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->pMonsterData->p30, "ptUnit->uTypeData.ptMonsterInfo->tUser.tServer.hAi");
    return (D2AiControlStrc*)pLocal1->pMonsterData->p30;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC44A0 {
struct D2AiControlStrc;
struct Object_140C9ED20;
struct UNIT;
struct Object_140CC44A0;
struct Object_140CC44A0
{
    char _unk0x00[0x60];
    void* p60;                          // 0x60
    int n68;                            // 0x68
    int n6C;                            // 0x6C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }

static __forceinline void* AIGENERAL_GetMinionOwner(void* pArg1)
{
    if (UnitGetType((UNIT*)pArg1) != 1)
    {
        return 0;
    }
    Object_140CC44A0* pLocal1 = (Object_140CC44A0*)CMNACCESS_GetMonsterUnk30((UNIT*)pArg1);
    if (!pLocal1)
    {
        return 0;
    }
    if (!pLocal1->p60)
    {
        return 0;
    }
    return Call_sub_000000014032BC80((Object_140C9ED20*)pLocal1->p60, pLocal1->n6C, pLocal1->n68);
}

}
struct Object_140BF2BC0;
struct UNIT;
struct Object_140BF2BC0
{
    char _unk0x00[0xFA];
    short nFA;                              // 0xFA
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline int DataTablesGetNumSkills(unsigned char a0) { return dbg_1404D4850::DataTablesGetNumSkills((unsigned char)a0); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline void sub_0000000140BFC420(unsigned char a0, void* a1, void* a2, int a3, void* a4) { dbg_140BFC420::sub_0000000140BFC420((unsigned char)a0, (void*)a1, (void*)a2, a3, (dbg_140BFC420::Object_140BFC420*)a4); }
static __forceinline void* sub_0000000140CC44A0(void* a0) { return (void*)dbg_140CC44A0::AIGENERAL_GetMinionOwner((void*)a0); }

// 0x0000000140369CC0
void sub_0000000140369CC0(UNIT* pArg1, int nArg2, void* pArg3)
{
    if (!pArg1 || UnitGetType(pArg1) != 1)
        return;
    void* pLocal1 = sub_0000000140CC44A0(pArg1);
    if (!pLocal1)
        return;
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
    Object_140BF2BC0* pLocal3 = (Object_140BF2BC0*)Call_sub_00000001400670E0(nLocal2, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Skills\\Skills.cpp", 0x13C1));
    if (!pLocal3 || pLocal3->nFA <= 0 || pLocal3->nFA > DataTablesGetNumSkills(nLocal2))
        return;
    sub_0000000140BFC420(nLocal2, pLocal1, pArg1, pLocal3->nFA, pArg3);
}
