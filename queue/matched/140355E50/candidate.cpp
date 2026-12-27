// The Debug build's source for this function (Iblis-2R-Debug 0x140DCA6B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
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
namespace dbg_1409DDA70 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;
struct Object_1409DDA70;
struct UNIT;
struct Object_1409DDA70
{
    short* p00;                             // 0x00
    Object_1409DDA70* p08;                  // 0x08
    char _unk0x10[0x3C];
    int n4C;                                // 0x4C
};
struct D2SkillListStrc
{
    Object_1409DDA70* p00;                  // 0x00
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* a0) { return (D2SkillListStrc*)dbg_1409F5D10::UNITS_GetSkillList((dbg_1409F5D10::UNIT*)a0); }

static __forceinline void* sub_00000001409DDA70(UNIT* pArg1, int nArg2, int nArg3)
{
    D2SkillListStrc* ptInfo = UNITS_GetSkillList(pArg1);
    BC_ASSERT(ptInfo);
    if (!ptInfo)
        return nullptr;
    Object_1409DDA70* pLocal1 = ptInfo->p00;
    if (!pLocal1)
        return nullptr;
    while (pLocal1)
    {
        if (*pLocal1->p00 == nArg2 && pLocal1->n4C == nArg3)
            return pLocal1;
        pLocal1 = pLocal1->p08;
    }
    return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A50 {
struct UNIT;

static __forceinline void* sub_00000001409DDA70(UNIT* a0, int a1, int a2) { return (void*)dbg_1409DDA70::sub_00000001409DDA70((dbg_1409DDA70::UNIT*)a0, a1, a2); }

static __forceinline void* sub_00000001409D4A50(UNIT* pUnit, int nArg1, int nArg2)
{
    return (void*)sub_00000001409DDA70(pUnit, nArg1, nArg2);
}

}
namespace dbg_140680250 {
static __forceinline int DataTablesGetNumPlayerClass(unsigned char nArg1)
{
    return 8;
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
namespace dbg_140388430 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_140388430
{
    char aData[0x12C];
};
struct Vector_140388430
{
    Element_140388430* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140388430& operator[](unsigned long long n);
};

__forceinline Element_140388430& Vector_140388430::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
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
namespace dbg_14039A1B0 {
static __forceinline long long sub_000000014039A1B0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14038E6C0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2SkillsTxt;
struct D2SkillsTxt
{
    char _unk0x00[0x23C];
    short n23C;                             // 0x23C
};
struct D2DataTablesStrc
{
    char _unk0x00[0x1190];
    unsigned char n1190;                    // 0x1190
};

static __forceinline void* sub_0000000140388430(void* a0, void* a1) { return (void*)&((dbg_140388430::Vector_140388430*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline D2SkillsTxt const* SKILLS_GetSkillsTxtRecord(unsigned char a0, int a1) { return (D2SkillsTxt const*)dbg_14038E5C0::SKILLS_GetSkillsTxtRecord((unsigned char)a0, a1); }
static __forceinline void* sub_000000014039A1B0(void* a0) { return (void*)(unsigned long long)dbg_14039A1B0::sub_000000014039A1B0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline void* sub_000000014038E6C0(unsigned char nArg1, int nArg2)
{
    D2SkillsTxt* pLocal1 = (D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(nArg1, nArg2);
    if (!pLocal1)
        return nullptr;
    int nLocal2 = pLocal1->n23C;
    D2DataTablesStrc* pLocal3 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT_TEXT(nLocal2 >= 0 && (unsigned long long)(long long)nLocal2 < (unsigned long long)sub_000000014039A1B0(&pLocal3->n1190), "nDesc >= 0 && size_t(nDesc) < dataTable->skillDescTbl.size()");
    if (nLocal2 < 0 || (unsigned long long)(long long)nLocal2 >= (unsigned long long)sub_000000014039A1B0(&pLocal3->n1190))
        return nullptr;
    void* pLocal4 = &pLocal3->n1190;
    return sub_0000000140388430(pLocal4, (void*)(long long)nLocal2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
namespace dbg_140505520 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_140505520
{
    char aData[0x144];
};
struct Vector_140505520
{
    Element_140505520* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140505520& operator[](unsigned long long n);
};

__forceinline Element_140505520& Vector_140505520::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_14050A860 {
static __forceinline long long sub_000000014050A860(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140506D80 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x1258];
    unsigned char n1258;                    // 0x1258
};

static __forceinline void* sub_0000000140505520(void* a0, void* a1) { return (void*)&((dbg_140505520::Vector_140505520*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_000000014050A860(void* a0) { return (void*)(unsigned long long)dbg_14050A860::sub_000000014050A860((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline void* DataTablesGetItemStatCost(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    BC_ASSERT_TEXT(nArg2 >= 0 && (unsigned long long)(long long)nArg2 < (unsigned long long)sub_000000014050A860(&pLocal1->n1258), "nStat >= 0 && size_t(nStat) < dataTable->statsTbl.size()");
    if (nArg2 < 0 || (unsigned long long)(long long)nArg2 >= (unsigned long long)sub_000000014050A860(&pLocal1->n1258))
        return nullptr;
    void* pLocal2 = &pLocal1->n1258;
    return sub_0000000140505520(pLocal2, (void*)(long long)nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140340BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140340BA0(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_0000000140340C70(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14091CCA0 {
static __forceinline void* sub_000000014091CCA0(void* pArg1, void* pArg2, unsigned char nArg3)
{
    return (void*)((long long)pArg2 - (long long)pArg1 >> 3);
}

}
namespace dbg_14091D2F0 {
static __forceinline void* sub_000000014091CCA0(void* a0, void* a1, unsigned char a2) { return (void*)dbg_14091CCA0::sub_000000014091CCA0((void*)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void* sub_000000014091D2F0(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = 0;
    return (void*)sub_000000014091CCA0(pArg1, pArg2, nLocal1);
}

}
namespace dbg_14091C6D0 {
static __forceinline void sub_000000014091C6D0(void*** pArg1, void* pArg2, unsigned char nArg3)
{
    *pArg1 = &(*pArg1)[(long long)pArg2];
}

}
namespace dbg_14091D260 {
static __forceinline void sub_000000014091C6D0(void* a0, void* a1, unsigned char a2) { dbg_14091C6D0::sub_000000014091C6D0((void***)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void sub_000000014091D260(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = 0;
    sub_000000014091C6D0(pArg1, pArg2, nLocal1);
}

}
namespace dbg_1409201A0 {
struct Object_14091F310;
struct Object_14091F310
{
    int n00;                            // 0x00
};

static __forceinline bool sub_00000001409201A0(void* pArg1, Object_14091F310* pArg2, int nArg3)
{
    return pArg2->n00 < nArg3;
}

}
namespace dbg_14091D750 {
struct Object_14091D680;
struct Object_14091D680
{
    char _unk0x00[0x8];
};

static __forceinline void sub_000000014091D260(void* a0, void* a1) { dbg_14091D260::sub_000000014091D260((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014091D2F0(void* a0, void* a1) { return (void*)dbg_14091D2F0::sub_000000014091D2F0((void*)a0, (void*)a1); }
static __forceinline bool sub_00000001409201A0(void* a0, void* a1, int a2) { return dbg_1409201A0::sub_00000001409201A0((void*)a0, (dbg_1409201A0::Object_14091F310*)a1, a2); }

static __forceinline void* sub_000000014091D750(Object_14091D680* pArg1, Object_14091D680* pArg2, int* pArg3, unsigned char nArg4)
{
    while (pArg1 != pArg2)
    {
        Object_14091D680* pLocal1 = pArg1;
        sub_000000014091D260(&pLocal1, (void*)((long long)sub_000000014091D2F0(pArg1, pArg2) / 2));
        if (sub_00000001409201A0(&nArg4, pLocal1, *pArg3))
        {
            pArg1 = pLocal1;
            ++pArg1;
        }
        else
            pArg2 = pLocal1;
    }
    return pArg1;
}

}
namespace dbg_1409226C0 {
static __forceinline long long sub_00000001409226C0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140922970 {
struct Object_140397860;
struct Object_140397860
{
    void** p00;                             // 0x00
    long long n08;                          // 0x08
};

static __forceinline void* sub_0000000140922970(Object_140397860* pArg1)
{
    return &pArg1->p00[pArg1->n08];
}

}
namespace dbg_140916FF0 {
struct Object_140916FF0;
struct Object_140916FF0
{
    unsigned char n00;                      // 0x00
};

static __forceinline int sub_0000000140340BA0(void* a0) { return dbg_140340BA0::sub_0000000140340BA0((void*)a0); }
static __forceinline void* sub_000000014091D2F0(void* a0, void* a1) { return (void*)dbg_14091D2F0::sub_000000014091D2F0((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014091D750(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_14091D750::sub_000000014091D750((dbg_14091D750::Object_14091D680*)a0, (dbg_14091D750::Object_14091D680*)a1, (int*)a2, (unsigned char)a3); }
static __forceinline void* sub_00000001409226C0(void* a0) { return (void*)(unsigned long long)dbg_1409226C0::sub_00000001409226C0((char*)a0); }
static __forceinline void* sub_0000000140922970(void* a0) { return (void*)dbg_140922970::sub_0000000140922970((dbg_140922970::Object_140397860*)a0); }

static __forceinline int sub_0000000140916FF0(void* pArg1, int nArg2)
{
    Object_140916FF0 tLocal1 = {};
    unsigned char nLocal2 = tLocal1.n00;
    unsigned char nLocal3 = nLocal2;
    void* pLocal4 = sub_0000000140922970(pArg1);
    void* pLocal5 = sub_00000001409226C0(pArg1);
    int* pLocal6 = (int*)sub_000000014091D750(pLocal5, pLocal4, &nArg2, nLocal3);
    if ((void*)pLocal6 == (void*)sub_0000000140922970(pArg1) || *pLocal6 != nArg2)
        return -1;
    return sub_0000000140340BA0(sub_000000014091D2F0(sub_00000001409226C0(pArg1), pLocal6));
}

}
namespace dbg_14091EBA0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_CAPTURE(capture, expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURE(...) __VA_ARGS__

struct Object_140388120;
struct Object_140388120
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* sub_000000014091EBA0(unsigned long long nArg2);
};

__forceinline void* Object_140388120::sub_000000014091EBA0(unsigned long long nArg2)
{
    BC_ASSERT_CAPTURE((&nArg2, this), nArg2 < this->n08, "n < m_size", "n", sub_0000000140334FE0, nArg2, this->n08);
    return (void**)this->p00 + (nArg2);
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT_CAPTURE
#undef BC_ASSERT
#undef D2_CAPTURE
}
namespace dbg_140917230 {
struct D2StatStrc;
struct D2StatsArrayStrc;

static __forceinline int sub_0000000140916FF0(void* a0, int a1) { return dbg_140916FF0::sub_0000000140916FF0((void*)a0, a1); }
static __forceinline void* sub_000000014091EBA0(void* a0, void* a1) { return (void*)((dbg_14091EBA0::Object_140388120*)a0)->sub_000000014091EBA0((unsigned long long)(unsigned long long)a1); }

static __forceinline D2StatStrc* STATLIST_FindStat(D2StatsArrayStrc* pArg1, int nArg2)
{
    int nLocal1 = sub_0000000140916FF0(pArg1, nArg2);
    if (nLocal1 < 0)
        return nullptr;
    return (D2StatStrc*)sub_000000014091EBA0(pArg1, (void*)(long long)nLocal1);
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
namespace dbg_140917570 {
struct Object_140917570;
struct Object_140917570_1;
struct Object_140917570_2;
struct UNIT;
struct Object_140917570_2
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x80];
    UNIT* pA0;                              // 0xA0
};
struct Object_140917570_1
{
    char _unk0x00[0x4];
    unsigned char an04[1];                  // 0x04
    char _unk0x05[0xF];
    unsigned char n14;                      // 0x14
    char _unk0x15[0x13];
    int n28;                                // 0x28
};
struct Object_140917570
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140917570(Object_140917570_2* pArg1, Object_140917570* pArg2, Object_140917570_1* pArg3)
{
    int nLocal1 = pArg2->n04;
    if (pArg3 && pArg3->an04[1] & g_dwBitMasks[1] && pArg1->n1C & 0x80000000)
    {
        Object_140917570_2* pLocal2 = pArg1;
        if ((!UnitGetType(pLocal2->pA0) || UnitGetType(pLocal2->pA0) == 1) && nLocal1 < pArg3->n28)
            nLocal1 = pArg3->n28 << pArg3->n14;
    }
    return nLocal1;
}

}
namespace dbg_1409176B0 {
struct Object_1409176B0;
struct Object_1409176B0
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x10];
    unsigned char n30;                      // 0x30
    char _unk0x31[0x77];
    unsigned char nA8;                      // 0xA8
};

static __forceinline void* sub_00000001409176B0(Object_1409176B0* pArg1)
{
    if ((pArg1->n1C & 0x80000000) != 0)
        return &pArg1->nA8;
    else
        return &pArg1->n30;
}

}
namespace dbg_1409176F0 {
struct D2StatStrc;
struct D2StatsArrayStrc;
struct Object_140917570;
struct Object_140917570_1;
struct Object_140917570_2;
struct Object_1409176B0;

static __forceinline D2StatStrc* STATLIST_FindStat(D2StatsArrayStrc* a0, int a1) { return (D2StatStrc*)dbg_140917230::STATLIST_FindStat((dbg_140917230::D2StatsArrayStrc*)a0, a1); }
static __forceinline int sub_0000000140917570(Object_140917570_2* a0, Object_140917570* a1, Object_140917570_1* a2) { return dbg_140917570::sub_0000000140917570((dbg_140917570::Object_140917570_2*)a0, (dbg_140917570::Object_140917570*)a1, (dbg_140917570::Object_140917570_1*)a2); }
static __forceinline void* sub_00000001409176B0(Object_1409176B0* a0) { return (void*)dbg_1409176B0::sub_00000001409176B0((dbg_1409176B0::Object_1409176B0*)a0); }

static __forceinline int sub_00000001409176F0(void* pArg1, int nArg2, void* pArg3)
{
    void* pLocal1 = sub_00000001409176B0((Object_1409176B0*)pArg1);
    void* pLocal2 = STATLIST_FindStat((D2StatsArrayStrc*)pLocal1, nArg2);
    if (!pLocal2)
    {
        return 0;
    }
    return sub_0000000140917570((Object_140917570_2*)pArg1, (Object_140917570*)pLocal2, (Object_140917570_1*)pArg3);
}

}
namespace dbg_140912380 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct ItemStatCostTxt;
struct D2StatListExStrc;
enum GameVersion : unsigned char;

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
static __forceinline ItemStatCostTxt* DataTablesGetItemStatCost(GameVersion a0, int a1) { return (ItemStatCostTxt*)dbg_140506D80::DataTablesGetItemStatCost((unsigned char)a0, a1); }
static __forceinline int sub_00000001409176F0(D2StatListExStrc* a0, int a1, ItemStatCostTxt* a2) { return dbg_1409176F0::sub_00000001409176F0((void*)a0, a1, (void*)a2); }

static __forceinline int StatsGetCurrentStat(UNIT* hUnit, int nStat, unsigned short nLayer)
{
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    ItemStatCostTxt* ptData = DataTablesGetItemStatCost((GameVersion)(!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet), nStat);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return sub_00000001409176F0(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
}
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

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
namespace dbg_140913CA0 {
#define BC_ASSERT(...) ((void)0)
struct TStats { char unk0x000[0x1C]; unsigned int dwFlags; char unk0x020[0xAF0 - 0x20]; unsigned int aBits[1]; };
struct Unit;
typedef Unit* UnitHandle;
static __forceinline TStats* UnitGetStats(UnitHandle a0) { return (TStats*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
#define STATS_UNITSTATS_FLAG 31
#define MAX_STATES 511
static __forceinline unsigned int StatsGetState(UnitHandle hUnit, int nState)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    TStats* ptStats = UnitGetStats(hUnit);
    if (!ptStats)
        return 0;
    BC_ASSERT(((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG))));
    if (!(((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))
        return 0;
    BC_ASSERT(nState >= 0 && nState < MAX_STATES);
    if (nState < 0 || nState >= MAX_STATES)
        return 0;
    return ptStats->aBits[nState >> 5] & g_dwBitMasks[nState & 31];
}
#undef BC_ASSERT
#undef STATS_UNITSTATS_FLAG
#undef MAX_STATES
}
namespace dbg_1409D1C80 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Unit;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline unsigned int StatsGetState(Unit* a0, int a1) { return (unsigned int)dbg_140913CA0::StatsGetState((dbg_140913CA0::UnitHandle)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int StatsGetState_1409D1C80(void* pArg1, int nArg2)
{
    switch (UnitGetType((UNIT*)pArg1))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)), "nShift >= 0 && nShift < DataTablesGetNumStates((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)))
    {
        return 0;
    }
    return StatsGetState((Unit*)pArg1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D8940 {
struct UNIT;

static __forceinline int StatsGetState(UNIT* a0, int a1) { return dbg_1409D1C80::StatsGetState_1409D1C80((void*)a0, a1); }

static __forceinline int sub_00000001409D8940(UNIT* pArg1)
{
    int nLocal1 = 0;
    if (StatsGetState(pArg1, 134))
        nLocal1 += 2;
    return nLocal1;
}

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
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F5900 {
static __forceinline int sub_00000001409F3900(void* a0, int a1) { return (int)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }

static __forceinline int sub_00000001409F5900(void* pArg1)
{
    return (int)sub_00000001409F3900(pArg1, 512);
}

}
namespace dbg_140AC8AA0 {
static __forceinline long long sub_0000000140AC8AA0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140AC97F0 {
struct Object_140AC97F0;
struct Object_140AC97F0_1;
struct Object_140AC97F0_1
{
    Object_140AC97F0* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_140AC97F0
{
    char _unk0x00[0x150];
};

static __forceinline void* sub_0000000140AC97F0(Object_140AC97F0_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
namespace dbg_140A8CDB0 {
struct D2DataTablesStrc;
struct Object_140A8CDB0;
struct Object_140AC97F0_1;
struct Object_140A8CDB0
{
    unsigned short n00;                     // 0x00
    char _unk0x02[0x6];
    int n08;                                // 0x08
    char _unk0x0C[0x144];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x520];
    unsigned char n520;                     // 0x520
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140AC8AA0(void* a0) { return (void*)(unsigned long long)dbg_140AC8AA0::sub_0000000140AC8AA0((char*)a0); }
static __forceinline void* sub_0000000140AC97F0(Object_140AC97F0_1* a0) { return (void*)dbg_140AC97F0::sub_0000000140AC97F0((dbg_140AC97F0::Object_140AC97F0_1*)a0); }

static __forceinline void* sub_0000000140A8CDB0(unsigned char nArg1, int nArg2, int nArg3)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    Object_140A8CDB0* pLocal2 = nullptr;
    unsigned short nLocal3 = (unsigned short)(nArg2 != 0 ? 100 : 0);
    Object_140AC97F0_1* pLocal4 = (Object_140AC97F0_1*)(&pLocal1->n520);
    Object_140A8CDB0* pLocal5 = (Object_140A8CDB0*)sub_0000000140AC8AA0(pLocal4);
    for (Object_140A8CDB0* pLocal6 = (Object_140A8CDB0*)sub_0000000140AC97F0(pLocal4); pLocal5 != pLocal6; ++pLocal5)
    {
        Object_140A8CDB0* pLocal7 = pLocal5;
        if (pLocal7->n08 == nArg3 && pLocal7->n00 == nLocal3)
        {
            pLocal2 = pLocal7;
            break;
        }
    }
    return pLocal2;
}

}
namespace dbg_1409FF7D0 {
enum class Byte : unsigned char {};
struct Object_1409FF7D0;
struct UNIT;
struct Object_1409FF7D0
{
    char _unk0x00[0x8C];
    char c8C;                               // 0x8C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int sub_00000001409F5900(void* a0) { return (int)dbg_1409F5900::sub_00000001409F5900((void*)a0); }
static __forceinline void* sub_0000000140A8CDB0(unsigned char a0, int a1, int a2) { return (void*)dbg_140A8CDB0::sub_0000000140A8CDB0((unsigned char)a0, a1, a2); }

static __forceinline int sub_00000001409FF7D0(UNIT* pArg1)
{
    if (UnitGetType(pArg1) == 1 && sub_00000001409F5900(pArg1))
    {
        unsigned char nLocal1 = (!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet);
        Object_1409FF7D0* pLocal3 = (Object_1409FF7D0*)sub_0000000140A8CDB0(nLocal1, Byte(nLocal1) != Byte(1) ? 1 : 0, (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId));
        if (pLocal3)
            return pLocal3->c8C >= 0 ? pLocal3->c8C : 8;
    }
    return 8;
}

}
namespace dbg_1409DF3A0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409DF3A0;
struct Object_1409DF3A0_1;
struct Object_1409DF3A0_2;
struct UNIT;
struct Object_1409DF3A0_2
{
    char _unk0x00[0x2];
    char c02;                               // 0x02
};
struct Object_1409DF3A0_1
{
    short n00;                              // 0x00
    char _unk0x02[0x2A];
    char c2C;                               // 0x2C
    char _unk0x2D[0x257];
    unsigned char n284;                     // 0x284
};
struct Object_1409DF3A0
{
    Object_1409DF3A0_1* ptData;             // 0x00
    char _unk0x08[0x38];
    int n40;                                // 0x40
    int n44;                                // 0x44
};

static __forceinline void* sub_000000014038E6C0(unsigned char a0, int a1) { return (void*)dbg_14038E6C0::sub_000000014038E6C0((unsigned char)a0, a1); }
static __forceinline int DataTablesGetNumSkills(unsigned char a0) { return dbg_1404D4850::DataTablesGetNumSkills((unsigned char)a0); }
static __forceinline int StatsGetCurrentStat(UNIT* a0, int a1, unsigned short a2) { return dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }
static __forceinline int sub_00000001409D8940(void* a0) { return dbg_1409D8940::sub_00000001409D8940((dbg_1409D8940::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int sub_00000001409F5900(void* a0) { return (int)dbg_1409F5900::sub_00000001409F5900((void*)a0); }
static __forceinline int sub_00000001409FF7D0(UNIT* a0) { return dbg_1409FF7D0::sub_00000001409FF7D0((dbg_1409FF7D0::UNIT*)a0); }

static __forceinline int sub_00000001409DF3A0(UNIT* pArg1, Object_1409DF3A0* ptSkill, unsigned char nArg3)
{
    BC_ASSERT(ptSkill && ptSkill->ptData);
    if (!ptSkill || !ptSkill->ptData)
        return 0;
    unsigned char ver = (!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet);
    Object_1409DF3A0_1* pLocal1 = ptSkill->ptData;
    int nSkill = pLocal1->n00;
    D2_ASSERT(nSkill >= 0 && nSkill <= DataTablesGetNumSkills(ver));
    if (nSkill < 0 || nSkill >= DataTablesGetNumSkills(ver))
        return 0;
    int nLocal2 = ptSkill->n44;
    if (!nArg3)
    {
        nLocal2 += sub_00000001409D8940(pArg1);
        nLocal2 += StatsGetCurrentStat(pArg1, 127, 0);
        bool bLocal3 = UnitGetType(pArg1) == 1 && sub_00000001409F5900(pArg1);
        int nLocal4 = bLocal3 ? sub_00000001409FF7D0(pArg1) : (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId);
        if (nLocal4 < 8 && (!UnitGetType(pArg1) || bLocal3))
        {
            if (pLocal1->c2C == nLocal4)
            {
                nLocal2 += StatsGetCurrentStat(pArg1, 83, (unsigned short)nLocal4);
                Object_1409DF3A0_2* pLocal5 = (Object_1409DF3A0_2*)sub_000000014038E6C0(ver, nSkill);
                if (pLocal5->c02)
                {
                    int nLocal6 = pLocal5->c02 + nLocal4 * 8 - 1;
                    nLocal2 += StatsGetCurrentStat(pArg1, 188, (unsigned short)nLocal6);
                }
                int nLocal7 = StatsGetCurrentStat(pArg1, 97, (unsigned short)nSkill);
                nLocal2 += nLocal7 > 3 ? 3 : nLocal7;
            }
            else
                nLocal2 += StatsGetCurrentStat(pArg1, 97, (unsigned short)nSkill);
        }
        else if (ptSkill->n40 <= 0)
            nLocal2 += StatsGetCurrentStat(pArg1, 97, (unsigned short)nSkill);
        else
        {
            int nLocal8 = StatsGetCurrentStat(pArg1, 97, (unsigned short)nSkill);
            if (nLocal8 != 0)
                nLocal2 += nLocal8 > 3 ? 3 : nLocal8;
        }
        if (pLocal1->n284 > 0)
            nLocal2 += StatsGetCurrentStat(pArg1, 126, (unsigned short)pLocal1->n284);
        nLocal2 += StatsGetCurrentStat(pArg1, 107, (unsigned short)nSkill);
    }
    return nLocal2;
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
static __forceinline int sub_00000001409DF3A0(void* a0, void* a1, unsigned char a2) { return dbg_1409DF3A0::sub_00000001409DF3A0((dbg_1409DF3A0::UNIT*)a0, (dbg_1409DF3A0::Object_1409DF3A0*)a1, (unsigned char)a2); }

static __forceinline int SkillsGetLevel(UNIT* hUnit, Object_1409D5AE0* pArg2, int nArg3, unsigned char nArg4)
{
    D2_ASSERT(hUnit);
    if (!hUnit || !pArg2)
        return 0;
    Object_1409D5AE0* pLocal1 = pArg2;
    int nLocal2 = pLocal1->n40;
    if (nArg3 != 0 && pLocal1->n4C == -1)
        nLocal2 += sub_00000001409DF3A0(hUnit, pLocal1, nArg4);
    nLocal2 = (nLocal2 > 0 ? nLocal2 : 0) < sub_0000000140924C10((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet), 0) ? nLocal2 > 0 ? nLocal2 : 0 : sub_0000000140924C10((!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet), 0);
    return nLocal2;
}
#undef BC_ASSERT
}
namespace dbg_140597370 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_CAPTURE(capture, expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURE(...) __VA_ARGS__

struct Object_140388510;
struct Object_140388510
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* sub_0000000140597370(unsigned long long nArg2);
};

__forceinline void* Object_140388510::sub_0000000140597370(unsigned long long nArg2)
{
    BC_ASSERT_CAPTURE((&nArg2, this), nArg2 < this->n08, "n < m_size", "n", sub_0000000140334FE0, nArg2, this->n08);
    return (int*)this->p00 + (nArg2);
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT_CAPTURE
#undef BC_ASSERT
#undef D2_CAPTURE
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
namespace dbg_1409DA400 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x11D0];
    unsigned char n11D0;                    // 0x11D0
    char _unk0x11D1[0x17];
    int n11E8;                              // 0x11E8
    char _unk0x11EC[0x4];
    unsigned char n11F0;                    // 0x11F0
};

static __forceinline void* sub_0000000140597370(void* a0, void* a1) { return (void*)((dbg_140597370::Object_140388510*)a0)->sub_0000000140597370((unsigned long long)(unsigned long long)a1); }
static __forceinline int DataTablesGetNumPlayerClass(unsigned char a0) { return dbg_140680250::DataTablesGetNumPlayerClass((unsigned char)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140949BF0(void* a0, void* a1) { return (void*)((dbg_140949BF0::Object_140949BF0*)a0)->sub_0000000140949BF0((unsigned long long)(unsigned long long)a1); }

static __forceinline int sub_00000001409DA400(unsigned char ver, int nClass, int nArg3)
{
    if (nClass < 0 || nClass >= DataTablesGetNumPlayerClass(ver))
        return -1;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(ver);
    BC_ASSERT(nArg3 >= 0 && nArg3 < *(int*)(pLocal2 = &pLocal1->n11D0));
    void* pLocal3;
    if (nArg3 < 0 || nArg3 >= *(int*)(pLocal3 = &pLocal1->n11D0, sub_0000000140597370(pLocal3, (void*)(long long)nClass)))
        return -1;
    void* pLocal4 = &pLocal1->n11F0;
    return *(short*)sub_0000000140949BF0(pLocal4, (void*)(long long)(nClass * pLocal1->n11E8 + nArg3));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409DA550 {
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x11D0];
    unsigned char n11D0;                    // 0x11D0
};

static __forceinline void* sub_0000000140597370(void* a0, void* a1) { return (void*)((dbg_140597370::Object_140388510*)a0)->sub_0000000140597370((unsigned long long)(unsigned long long)a1); }
static __forceinline int DataTablesGetNumPlayerClass(unsigned char a0) { return dbg_140680250::DataTablesGetNumPlayerClass((unsigned char)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int sub_00000001409DA550(unsigned char ver, int nClass)
{
    if (nClass < 0 || nClass >= DataTablesGetNumPlayerClass(ver))
        return 0;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(ver);
    void* pLocal2 = &pLocal1->n11D0;
    return *(int*)sub_0000000140597370(pLocal2, (void*)(long long)nClass);
}
#undef BC_ASSERT
}
namespace dbg_140C83200 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C83200;
struct Object_140C83200
{
    char _unk0x00[0xC];
    unsigned char n0C;                  // 0x0C
};

static __forceinline int ClientGetClassId(void* pArg1)
{
    Object_140C83200* ptClient = (Object_140C83200*)pArg1;
    D2_ASSERT(ptClient);
    return ptClient->n0C;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F37A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2PlayerDataStrc;
enum D2UnitType { UNIT_PLAYER = 0 };
struct UNIT
{
    D2UnitType dwUnitType;
    unsigned char padding[0x10 - sizeof(int)];
    D2PlayerDataStrc* pMonsterData;
};
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    BC_ASSERT_TEXT(pUnit->dwUnitType == UNIT_PLAYER, "ptUnit->eType == UNIT_PLAYER");
    return pUnit->pMonsterData;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C99910 {
struct UNIT;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                           // +0xF0
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* a0) { return (D2PlayerDataStrc*)dbg_1409F37A0::UnitGetPlayerInfo((dbg_1409F37A0::UNIT*)a0); }

static __forceinline D2ClientStrc* UnitGetClient(UNIT* pPlayer)
{
    if (!pPlayer || UnitGetType(pPlayer) != 0)
        return nullptr;
    D2PlayerDataStrc* pData = UnitGetPlayerInfo(pPlayer);
    return pData->pClient;
}

}
namespace dbg_140DD72C0 {
struct D2DataTablesStrc;
struct Object_140DD72C0;
struct Object_140DD72C0
{
    char _unk0x00[0x11E8];
    int n11E8;                              // 0x11E8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int sub_0000000140DD72C0(unsigned char nArg1)
{
    return ((Object_140DD72C0*)DATATBLS_GetDataTables(nArg1))->n11E8;
}

}
struct D2ClientStrc;
struct Object_1409D5AE0;
struct UNIT;
struct Object_140DCA6B0;
struct Object_140DCA6B0_1;
struct Object_140DCA6B0_2;
struct Object_140DCA6B0
{
    void* p00;                          // 0x00
};
struct Object_140DCA6B0_1
{
    char _unk0x00[0x106];
    unsigned char n106;                 // 0x106
};
struct Object_140DCA6B0_2
{
    unsigned short n00;                 // 0x00
    unsigned char n02;                  // 0x02
};

static __forceinline void* sub_00000001409D4A50(void* a0, int a1, int a2) { return (void*)dbg_1409D4A50::sub_00000001409D4A50((dbg_1409D4A50::UNIT*)a0, a1, a2); }
static __forceinline int SkillsGetLevel(UNIT* a0, Object_1409D5AE0* a1, int a2, unsigned char a3) { return dbg_1409D5AE0::SkillsGetLevel((dbg_1409D5AE0::UNIT*)a0, (dbg_1409D5AE0::Object_1409D5AE0*)a1, a2, (unsigned char)a3); }
static __forceinline int sub_00000001409DA400(unsigned char a0, int a1, int a2) { return dbg_1409DA400::sub_00000001409DA400((unsigned char)a0, a1, a2); }
static __forceinline int sub_00000001409DA550(unsigned char a0, int a1) { return dbg_1409DA550::sub_00000001409DA550((unsigned char)a0, a1); }
static __forceinline int ClientGetClassId(void* a0) { return dbg_140C83200::ClientGetClassId((void*)a0); }
static __forceinline D2ClientStrc* UnitGetClient(UNIT* a0) { return (D2ClientStrc*)dbg_140C99910::UnitGetClient((dbg_140C99910::UNIT*)a0); }
static __forceinline int sub_0000000140DD72C0(unsigned char a0) { return dbg_140DD72C0::sub_0000000140DD72C0((unsigned char)a0); }

// 0x0000000140355E50
int sub_0000000140355E50(Object_140DCA6B0_1* pArg1, void* pArg2, Object_140DCA6B0* pArg3, unsigned long long nArg4)
{
    unsigned long long nLocal1 = (unsigned long long)pArg3->p00;
    if ((char*)(void*)nLocal1 + sub_0000000140DD72C0(pArg1->n106) + 2 > (void*)nArg4)
    {
        return 1;
    }
    ((Object_140DCA6B0_2*)nLocal1)->n00 = 0x6669;
    nLocal1 += 2;
    int nLocal2 = ClientGetClassId(UnitGetClient((UNIT*)pArg2));
    if (nLocal2 >= 8)
    {
        return 2;
    }
    int nLocal3 = 0;
    for (; nLocal3 < sub_00000001409DA550(pArg1->n106, nLocal2); ++nLocal3)
    {
        int nLocal4 = sub_00000001409DA400(pArg1->n106, nLocal2, nLocal3);
        *(unsigned char*)((char*)((void*)nLocal1) + 0) = (unsigned char)SkillsGetLevel((UNIT*)pArg2, (Object_1409D5AE0*)sub_00000001409D4A50(pArg2, nLocal4, -1), 0, 0);
        ++nLocal1;
    }
    pArg3->p00 = (void*)nLocal1;
    return 0;
}
