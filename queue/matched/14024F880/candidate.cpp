// The Debug build's source for this function (Iblis-2R-Debug 0x1409DD7A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_140502C70 {
static __forceinline void* sub_0000000140502C70(int* pArg1, int* pArg2, int* pArg3)
{
    int* pLocal1;
    if (*pArg1 < *pArg2)
        pLocal1 = pArg2;
    else
    {
        int* pLocal2 = *pArg1 > *pArg3 ? pArg3 : pArg1;
        pLocal1 = pLocal2;
    }
    int* pLocal3 = pLocal1;
    return pLocal3;
}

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
struct D2SkillsTxt;
struct Object_1401B5340;
struct Object_1409D5AE0;
struct UNIT;
struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int an190[1];                           // 0x190
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline void* sub_0000000140502C70(void* a0, void* a1, void* a2) { return (void*)dbg_140502C70::sub_0000000140502C70((int*)a0, (int*)a1, (int*)a2); }
static __forceinline void* sub_00000001409D4A80(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409D4A80::sub_00000001409D4A80((void*)a0, a1, (unsigned char)a2); }
static __forceinline int SkillsGetLevel(UNIT* a0, Object_1409D5AE0* a1, int a2, unsigned char a3) { return dbg_1409D5AE0::SkillsGetLevel((dbg_1409D5AE0::UNIT*)a0, (dbg_1409D5AE0::Object_1409D5AE0*)a1, a2, (unsigned char)a3); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240
#define DebugTrace(...) ((void)0)

// 0x000000014024F880
int sub_000000014024F880(UNIT* pArg1, int nArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    D2SkillsTxt* pLocal2 = (D2SkillsTxt*)Call_sub_0000000140067390(nLocal1, nArg2);
    if (!pLocal2)
        return 0;
    Object_1409D5AE0* pLocal3 = (Object_1409D5AE0*)sub_00000001409D4A80(pArg1, nArg2, 1);
    int nLocal4 = pLocal3 ? SkillsGetLevel(pArg1, pLocal3, 1, 0) : 0;
    switch (nArg2)
    {
    case 391:
    case 419:
        {
            float fLocal5 = (float)sub_000000014028D240(nLocal1, (Object_1401B5340*)pArg1, pLocal2->an190[4], nArg2, nLocal4);
            float fLocal6 = (float)sub_000000014028D240(nLocal1, (Object_1401B5340*)pArg1, pLocal2->an190[5], nArg2, nLocal4);
            if (fLocal6 == 0.0f)
            {
                DebugTrace((char const*)"[SkillGetSkillPopcornParamValue] Cleave Calc6 Number of slices is 0");
                return 0;
            }
            int nLocal7 = 360;
            int nLocal8 = 0;
            int nLocal9 = (int)(fLocal5 / fLocal6 * 3.6e+02f);
            return *(int*)sub_0000000140502C70(&nLocal9, &nLocal8, &nLocal7);
        }
    default:
        DebugTrace((char const*)"[SkillGetSkillPopcornParamValue] No special-case for skill %d paramIdx %d", nArg2, 0);
    }
    return 0;
}
