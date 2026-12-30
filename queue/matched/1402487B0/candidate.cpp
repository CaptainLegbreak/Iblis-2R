// The Debug build's source for this function (Iblis-2R-Debug 0x1409D4510) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1403883C0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1403883C0
{
    char aData[0x2EC];
};
struct Vector_1403883C0
{
    Element_1403883C0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1403883C0& operator[](unsigned long long n);
};

__forceinline Element_1403883C0& Vector_1403883C0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_14039A190 {
static __forceinline long long sub_000000014039A190(char* pThis)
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
namespace dbg_14038E5C0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2SkillsTxt;
struct D2DataTablesStrc
{
    char _unk0x00[0x11B0];
    unsigned char n11B0;                    // 0x11B0
};

static __forceinline void* sub_00000001403883C0(void* a0, void* a1) { return (void*)&((dbg_1403883C0::Vector_1403883C0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_000000014039A190(void* a0) { return (void*)(unsigned long long)dbg_14039A190::sub_000000014039A190((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline D2SkillsTxt const* SKILLS_GetSkillsTxtRecord(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT_TEXT(nArg2 >= 0 && (unsigned long long)(long long)nArg2 < (unsigned long long)sub_000000014039A190(&pLocal1->n11B0), "nSkill >= 0 && size_t(nSkill) < dataTable->skillDataTbl.size()");
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_000000014039A190(&pLocal1->n11B0))
        return nullptr;
    void* pLocal2 = &pLocal1->n11B0;
    return (D2SkillsTxt const*)sub_00000001403883C0(pLocal2, (void*)(long long)nArg2);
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
namespace dbg_140420FD0 {
static __forceinline long long sub_0000000140420FD0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1409E5DE0 {
struct D2DataTablesStrc;
struct Object_1409E5DE0;
struct Object_1409E5DE0
{
    char _unk0x00[0x1208];
    unsigned char n1208;                    // 0x1208
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_0000000140420FD0(void* a0) { return (void*)(unsigned long long)dbg_140420FD0::sub_0000000140420FD0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int sub_00000001409E5DE0(unsigned char nArg1)
{
    return sub_0000000140382210(sub_0000000140420FD0(&((Object_1409E5DE0*)DATATBLS_GetDataTables(nArg1))->n1208));
}

}
namespace dbg_140949BF0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_CAPTURE(capture, expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURE(...) __VA_ARGS__

struct Object_140949BF0;
struct Object_140949BF0
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* sub_0000000140949BF0(unsigned long long nArg2);
};

__forceinline void* Object_140949BF0::sub_0000000140949BF0(unsigned long long nArg2)
{
    BC_ASSERT_CAPTURE((&nArg2, this), nArg2 < this->n08, "n < m_size", "n", sub_0000000140334FE0, nArg2, this->n08);
    return (short*)this->p00 + (nArg2);
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT_CAPTURE
#undef BC_ASSERT
#undef D2_CAPTURE
}
namespace dbg_1409E5E20 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x1208];
    unsigned char n1208;                    // 0x1208
};

static __forceinline void* sub_0000000140420FD0(void* a0) { return (void*)(unsigned long long)dbg_140420FD0::sub_0000000140420FD0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140949BF0(void* a0, void* a1) { return (void*)((dbg_140949BF0::Object_140949BF0*)a0)->sub_0000000140949BF0((unsigned long long)(unsigned long long)a1); }

static __forceinline short sub_00000001409E5E20(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT_TEXT(nArg2 >= 0 && (unsigned long long)(long long)nArg2 < (unsigned long long)sub_0000000140420FD0(&pLocal1->n1208), "idx >= 0 && size_t(idx) < dataTable->passiveSkills.size()");
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_0000000140420FD0(&pLocal1->n1208))
        return -1;
    void* pLocal2 = &pLocal1->n1208;
    return *(unsigned short*)sub_0000000140949BF0(pLocal2, (void*)(long long)nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
struct D2SkillsTxt;
struct UNIT;
struct D2SkillsTxt
{
    char _unk0x00[0xB4];
    short nB4;                              // 0xB4
};

static __forceinline D2SkillsTxt const* SKILLS_GetSkillsTxtRecord(unsigned char a0, int a1) { return (D2SkillsTxt const*)dbg_14038E5C0::SKILLS_GetSkillsTxtRecord((unsigned char)a0, a1); }
struct Unit_140255BE0;
struct D2UnitStrc;
unsigned int sub_0000000140255660(D2UnitStrc*, int);   // 0x0000000140255660
static __forceinline unsigned int Call_sub_0000000140255660(void* a0, int a1) { return sub_0000000140255660((D2UnitStrc*)a0, a1); }
struct Unit;
void SKILLS_RefreshSkill(Unit*, int, unsigned char);   // 0x0000000140248460
// iblis: differs the caller widens the flag from its low byte again, so it hands over a byte
static __forceinline void Call_SKILLS_RefreshSkill(void* a0, int a1, unsigned char a2) { SKILLS_RefreshSkill((Unit*)a0, a1, a2); }
static __forceinline void* sub_00000001409D4A80(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409D4A80::sub_00000001409D4A80((void*)a0, a1, (unsigned char)a2); }
static __forceinline int sub_00000001409E5DE0(unsigned char a0) { return dbg_1409E5DE0::sub_00000001409E5DE0((unsigned char)a0); }
static __forceinline short sub_00000001409E5E20(unsigned char a0, int a1) { return dbg_1409E5E20::sub_00000001409E5E20((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

// 0x00000001402487B0
void SKILLS_RefreshPassiveSkills(UNIT* pArg1, unsigned char nArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    int nLocal2 = sub_00000001409E5DE0(nLocal1);
    for (int nLocal3 = 0; nLocal3 < nLocal2; ++nLocal3)
    {
        int nLocal4 = sub_00000001409E5E20(nLocal1, nLocal3);
        D2SkillsTxt* pLocal5 = (D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(nLocal1, nLocal4);
        if (!pLocal5 || pLocal5->nB4 <= 0)
            continue;
        void* pLocal6 = sub_00000001409D4A80(pArg1, nLocal4, 0);
        if (pLocal6 && Call_sub_0000000140255660(pArg1, pLocal5->nB4))
            Call_SKILLS_RefreshSkill(pArg1, nLocal4, nArg2);
    }
}
