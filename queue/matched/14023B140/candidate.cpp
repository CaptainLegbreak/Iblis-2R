// The Debug build's source for this function (Iblis-2R-Debug 0x140A00A00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_1409D5A20 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409D5A20;
struct Object_1409D5A20
{
    void* p00;                          // 0x00
};

static __forceinline void* SKILLS_GetSkillsTxtRecordFromSkill(void* pArg1)
{
    Object_1409D5A20* pLocal1 = (Object_1409D5A20*)pArg1;
    BC_ASSERT_TEXT(pLocal1 && pLocal1->p00, "ptSkill && ptSkill->ptData");
    if (!pLocal1)
    {
        return 0;
    }
    return pLocal1->p00;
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
namespace dbg_1409D4A20 {
struct D2SkillStrc;
struct D2SkillListStrc
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pArg1)
{
    if (!pArg1)
        return nullptr;
    return (D2SkillStrc*)pArg1->p18;
}

}
namespace dbg_1409F64E0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1404A1AD0_1;
struct D2SkillStrc;
struct Object_1404F5690;
struct Object_1404F5690_1;
struct D2PlayerDataStrc;
struct ACT;
struct D2DynamicPathStrc;
struct UNIT;
struct D2StatListExStrc;
struct D2GameStrc;
struct D2SkillListStrc;
struct Object_140C1E780;
typedef void (*Fn_140E5E130)(void*, void*);

struct D2SkillStrc
{
    Object_1404A1AD0_1* pSkillsTxt;                  // +0x00
    D2SkillStrc* pNextSkill;                         // +0x08
    int n10;                                         // +0x10
    unsigned int dwFlags;                            // +0x14
    int n18;                                         // +0x18
    int n1C;                                         // +0x1C
    int n20;                                         // +0x20
    union
    {
        unsigned char n24;                           // +0x24
        int nParam1;                                 // +0x24
    };
    int n28;                                         // +0x28
    int n2C;                                         // +0x2C
    int n30;                                         // +0x30
    unsigned char quantity;                          // +0x34
    char _unk0x35[0x3];
    Fn_140E5E130 p38;                                // +0x38
    int n40;                                         // +0x40
    char _unk0x44[0x8];
    union
    {
        int n4C;                                     // +0x4C
        int nOwnerGUID;                              // +0x4C
    };
    int nCharges;                                    // +0x50
};

struct D2SkillListStrc
{
    D2SkillStrc* p00;                                // +0x00
    Object_1404F5690* p08;                           // +0x08
    Object_1404F5690_1* p10;                         // +0x10
    void* p18;                                       // +0x18
    void* p20;                                       // +0x20
};

struct UNIT
{
    int eType;                                       // +0x00
    union
    {
        int dwClassId;                               // +0x04
        short n04;                                   // +0x04
    };
    union
    {
        int dwUnitId;                                // +0x08
        int n08;                                     // +0x08
    };
    int dwAnimMode;                                  // +0x0C
    D2PlayerDataStrc* uTypeData;                     // +0x10
    unsigned char nAct;                              // +0x18
    char _unk0x19[0x7];
    ACT* pDrlgAct;                                   // +0x20
    unsigned char n28;                               // +0x28
    char _unk0x29[0xB];
    int dwGameVersion;                               // +0x34
    D2DynamicPathStrc* pDynamicPath;                 // +0x38
    void* hAnimSequence;                             // +0x40
    unsigned int n48;                                // +0x48
    int nSeqCurrentFramePrecise;                     // +0x4C
    int n50;                                         // +0x50
    unsigned int dwSeqSpeed;                         // +0x54
    int n58;                                         // +0x58
    char _unk0x5C[0x4];
    int n60;                                         // +0x60
    char _unk0x64[0x4];
    short wAnimSpeed;                                // +0x68
    unsigned char nActionFrame;                      // +0x6A
    char _unk0x6B[0x5];
    UNIT* pUpdateUnit;                               // +0x70
    void* pRoomTileData;                             // +0x78
    char _unk0x80[0x8];
    D2StatListExStrc* pStatListEx;                   // +0x88
    unsigned char n90;                               // +0x90
    char _unk0x91[0x17];
    void* pUnitSfxData;                              // +0xA8
    char _unk0xB0[0x2];
    union
    {
        short nB2;                                   // +0xB2
        unsigned short nUpdateType;                  // +0xB2
    };
    char _unk0xB4[0x4];
    UNIT* pB8;                                       // +0xB8
    void* pQuestEventList;                           // +0xC0
    unsigned char nC8;                               // +0xC8
    char _unk0xC9[0x7];
    void* pD0;                                       // +0xD0
    D2GameStrc* pGame;                               // +0xD8
    char _unk0xE0[0x8];
    int nE8;                                         // +0xE8
    int nEC;                                         // +0xEC
    char _unk0xF0[0x8];
    void* pHoverText;                                // +0xF8
    D2SkillListStrc* pSkills;                        // +0x100
    Object_140C1E780* p108;                          // +0x108
    int dwNodeIndex;                                 // +0x110
    char _unk0x114[0x4];
    unsigned int dwTickCount;                        // +0x118
    char _unk0x11C[0x8];
    unsigned int dwFlags;                            // +0x124
    char _unk0x128[0x4];
    int n12C;                                        // +0x12C
    int nTargetListNo;                               // +0x130
    char _unk0x134[0x4];
    unsigned long long nTimestamp;                   // +0x138
    char _unk0x140[0x10];
    UNIT* pChangeNextUnit;                           // +0x150
    UNIT* p158;                                      // +0x158
    UNIT* ptRoomNext;                                // +0x160
    char _unk0x168[0x10];
    int cachedType;                                  // +0x178
    int cachedKind;                                  // +0x17C
    int width;                                       // +0x180
    int height;                                      // +0x184
    int field188;                                    // +0x188
    unsigned char n18C;                              // +0x18C
    char _unk0x18D[0x3];
    int n190;                                        // +0x190
    int n194;                                        // +0x194
    int n198;                                        // +0x198
    int n19C;                                        // +0x19C
    int n1A0;                                        // +0x1A0
    int n1A4;                                        // +0x1A4
    unsigned char n1A8;                              // +0x1A8
    char _unk0x1A9[0x3];
    int n1AC;                                        // +0x1AC
    int n1B0;                                        // +0x1B0
    union
    {
        bool b1B4;                                   // +0x1B4
        unsigned char n1B4;                          // +0x1B4
    };
    char _unk0x1B5[0x1];
    unsigned short n1B6;                             // +0x1B6
    unsigned short n1B8;                             // +0x1B8
    union
    {
        unsigned char n1BA;                          // +0x1BA
        unsigned char portalDestLevelId;             // +0x1BA
    };
    char _unk0x1BB[0x2];
    unsigned char nDataSet;                          // +0x1BD
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* a0) { return (D2SkillStrc*)dbg_1409D4A20::SKILLS_GetUsedSkillFromSkillList((dbg_1409D4A20::D2SkillListStrc*)a0); }

static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return SKILLS_GetUsedSkillFromSkillList(hUnit->pSkills);
}
#undef BC_ASSERT
}
namespace dbg_140867EE0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_CAPTURE(capture, expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURE(...) __VA_ARGS__

struct Object_140388510;
struct Object_140388510
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
    void* sub_0000000140867EE0(unsigned long long nArg2);
};

__forceinline void* Object_140388510::sub_0000000140867EE0(unsigned long long nArg2)
{
    BC_ASSERT_CAPTURE((&nArg2, this), nArg2 < this->n08, "n < m_size", "n", sub_0000000140334FE0, nArg2, this->n08);
    return (int*)this->p00 + (nArg2);
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT_CAPTURE
#undef BC_ASSERT
#undef D2_CAPTURE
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
namespace dbg_14068C070 {
static __forceinline long long sub_000000014068C070(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1409E5DA0 {
struct D2DataTablesStrc;
struct Object_1409E5DA0;
struct Object_1409E5DA0
{
    char _unk0x00[0x1348];
    unsigned char n1348;                    // 0x1348
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014068C070(void* a0) { return (void*)(unsigned long long)dbg_14068C070::sub_000000014068C070((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumItemTypes(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014068C070(&((Object_1409E5DA0*)DATATBLS_GetDataTables(nArg1))->n1348));
}

}
namespace dbg_140A41060 {
#define BC_ASSERT(...) ((void)0)
struct D2DataTablesStrc;
struct D2DataTablesStrc
{
    char _unk0x00[0x1360];
    int n1360;                              // 0x1360
    char _unk0x1364[0x4];
    unsigned char n1368;                    // 0x1368
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
static __forceinline void* sub_0000000140867EE0(void* a0, void* a1) { return (void*)((dbg_140867EE0::Object_140388510*)a0)->sub_0000000140867EE0((unsigned long long)(unsigned long long)a1); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int DataTablesGetNumItemTypes(unsigned char a0) { return dbg_1409E5DA0::DataTablesGetNumItemTypes((unsigned char)a0); }

static __forceinline int sub_0000000140A41060(unsigned char ver, int nType, int nItemType)
{
    BC_ASSERT(nType >= 0 && nType < DataTablesGetNumItemTypes(ver));
    if (nType < 0 || nType >= DataTablesGetNumItemTypes(ver))
        return 0;
    BC_ASSERT(nItemType >= 0 && nItemType < DataTablesGetNumItemTypes(ver));
    if (nItemType < 0 || nItemType >= DataTablesGetNumItemTypes(ver))
        return 0;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(ver);
    void* pLocal2 = &pLocal1->n1368;
    int* pLocal3 = (int*)sub_0000000140867EE0(pLocal2, (void*)(long long)(nType * pLocal1->n1360));
    return pLocal3[nItemType >> 5] & ((unsigned int*)g_dwBitMasks)[nItemType & 0x1F];
}
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_00000001405581D0(D2AssertSite*, const char*, ...);

struct D2AssertSite;
struct D2SkillStrc;
struct UNIT;
struct Object_140A00A00;
struct Object_140A00A00_1;
struct Object_140A00A00_1
{
    char _unk0x00[0x6];
};
struct Object_140A00A00
{
    char _unk0x00[0x34];
    char n34;                           // 0x34
    char _unk0x35[0x3];
    Object_140A00A00_1 a38[1];
};

static __forceinline void* SKILLS_GetSkillsTxtRecordFromSkill(void* a0) { return (void*)dbg_1409D5A20::SKILLS_GetSkillsTxtRecordFromSkill((void*)a0); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }
static __forceinline int sub_0000000140A41060(unsigned char a0, int a1, int a2) { return dbg_140A41060::sub_0000000140A41060((unsigned char)a0, a1, a2); }
int ITEMSIsA(UNIT*, int);   // 0x000000014022CD00

// 0x000000014023B140
bool sub_000000014023B140(void* pArg1, unsigned char nArg2, void* pArg3, void* pArg4, unsigned short nArg5, int nArg6)
{
    bool nLocal1 = !nArg5 || (nArg5 == 2 && nArg2) || (nArg5 == 1 && !nArg2);
    if (!nLocal1)
    {
        return false;
    }
    if (nArg6)
    {
        switch ((int)nArg5)
        {
        case 0:
        case 1:
            if (!ITEMSIsA((UNIT*)pArg3, nArg6) && !ITEMSIsA((UNIT*)pArg4, nArg6))
            {
                return false;
            }
            break;
        case 2:
            if (!ITEMSIsA((UNIT*)pArg3, nArg6) || !ITEMSIsA((UNIT*)pArg4, nArg6))
            {
                return false;
            }
            break;
        default:
            D2_ASSERT(false);
            return false;
        }
        if (nArg6 == 48)
        {
            void* pLocal2 = UNITS_GetUsedSkill((UNIT*)pArg1);
            if (!pLocal2)
            {
                return false;
            }
            Object_140A00A00* pLocal3 = (Object_140A00A00*)SKILLS_GetSkillsTxtRecordFromSkill(pLocal2);
            if (!pLocal3)
            {
                return false;
            }
            short nLocal4 = (short)((unsigned short*)(&pLocal3->a38[0]))[0];
            if (pLocal3->n34 != 2 || nLocal4 <= 0 || !sub_0000000140A41060(UnitGetGameVersion((UNIT const*)pArg1), nLocal4, 48))
            {
                return false;
            }
        }
    }
    return true;
}
