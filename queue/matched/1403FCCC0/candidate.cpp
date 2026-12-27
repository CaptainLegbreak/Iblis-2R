// The Debug build's source for this function (Iblis-2R-Debug 0x140E48950) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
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
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409A1B90 {
static __forceinline long long sub_00000001409A1B90(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14098BBE0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1408F87B0
{
    char aData[0x1C0];
};
struct Vector_1408F87B0
{
    Element_1408F87B0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1408F87B0& operator[](unsigned long long n);
};

__forceinline Element_1408F87B0& Vector_1408F87B0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_14095E020 {
struct D2DataTablesStrc
{
    char _unk0x00[0x15A0];
    unsigned char n15A0;                // 0x15A0
};
struct D2ItemsTxt
{
    char _unk0x00[0x1C0];
};

D2DataTablesStrc const* sub_0000000140924590(unsigned char);
static __forceinline void* sub_00000001409A1B90(void* a0) { return (void*)(unsigned long long)dbg_1409A1B90::sub_00000001409A1B90((char*)a0); }
static __forceinline void* sub_000000014098BBE0(void* a0, void* a1) { return (void*)&((dbg_14098BBE0::Vector_1408F87B0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline D2ItemsTxt* DataTables_GetItemsTxt(unsigned char nArg1, int nArg2)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)sub_0000000140924590(nArg1);
    if ((unsigned int)nArg2 >= (unsigned int)sub_00000001409A1B90(&pLocal1->n15A0))
        return 0;
    void* pLocal2 = &pLocal1->n15A0;
    return (D2ItemsTxt*)sub_000000014098BBE0(pLocal2, (void*)(long long)(unsigned int)nArg2);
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
struct UNIT
{
    char _unk0x00[0x4];
    unsigned int dwClassId;                  // +0x04
};

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
        return ~0u;
    return hUnit->dwClassId;
}

}
namespace dbg_140A42040 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemsTxt;
struct UNIT;
struct D2ItemsTxt
{
    char _unk0x00[0x11E];
    unsigned char n11E;                     // 0x11E
    unsigned char n11F;                     // 0x11F
};

static __forceinline D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char a0, int a1) { return (D2ItemsTxt*)dbg_14095E020::DataTables_GetItemsTxt((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return (int)dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline void sub_0000000140A42040(UNIT* hItem, unsigned char* pArg2, unsigned char* pArg3, void* pArg4, void* pArg5)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    int nLocal1 = UnitGetClassEx(hItem, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x72E);
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)hItem);
    D2ItemsTxt* ptStats = DATATBLS_GetItemsTxtRecord(nLocal2, nLocal1);
    BC_ASSERT(ptStats);
    if (ptStats)
    {
        *pArg2 = ptStats->n11E;
        *pArg3 = ptStats->n11F;
    }
}
#undef BC_ASSERT
}
namespace dbg_140A75910 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    DEBUG_MAGIC_TAG = 0x1020304,
};
struct Object_140A75910;
struct Object_140A75910_1;
struct UNIT;
struct Object_140A75910_1
{
    int dwDebugMagicTag;                    // 0x00
    char _unk0x04[0x3C];
    UNIT* p40;                              // 0x40
};
struct Object_140A75910
{
    Object_140A75910_1* p00;                // 0x00
    char _unk0x08[0x10];
    char nInvPage;                          // 0x18
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void sub_0000000140A42040(void* a0, void* a1, void* a2, void* a3, int a4) { dbg_140A42040::sub_0000000140A42040((dbg_140A42040::UNIT*)a0, (unsigned char*)a1, (unsigned char*)a2, (void*)a3, (void*)(unsigned long long)a4); }
void* sub_0000000140A73050(void*, void*, int);

static __forceinline void sub_0000000140A75910(Object_140A75910_1* pInventory, UNIT* pArg2, int page, int nArg4, int nArg5)
{
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A6C8B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140A74310;
struct Object_140A74310_1;
struct Object_140A74310_3;
struct Object_140A75910_1;
struct UNIT;
struct Object_140A6C8B0;
struct Object_140A6C8B0_1;
struct Object_140A6C8B0
{
    int n00;                            // 0x00
};
struct Object_140A6C8B0_1
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};

extern char g_00000001499A4C20[];   // 0x00000001418A6950
// iblis: differs the debug build's source gives it this type
struct Grid;
struct Inventory;
struct Info;
Grid* INVENTORY_GetGrid(Inventory*, unsigned long long, Info const*);   // 0x000000014023E110
static __forceinline void* Call_INVENTORY_GetGrid(Object_140A74310* a0, Object_140A74310_1* a1, Object_140A74310_3* a2) { return (void*)INVENTORY_GetGrid((Inventory*)a0, (unsigned long long)(unsigned long long)a1, (Info const*)a2); }
static __forceinline void sub_0000000140A75910(Object_140A75910_1* a0, UNIT* a1, int a2, int a3, int a4) { dbg_140A75910::sub_0000000140A75910((dbg_140A75910::Object_140A75910_1*)a0, (dbg_140A75910::UNIT*)a1, a2, a3, a4); }

static __forceinline void* sub_0000000140A6C8B0(void* hInventory, int nArg2)
{
    D2_ASSERT(hInventory);
    if (!hInventory)
    {
        return 0;
    }
    Object_140A6C8B0* pLocal1 = (Object_140A6C8B0*)hInventory;
    BC_ASSERT_TEXT(pLocal1->n00 == 0x1020304, "pInventory->dwDebugMagicTag == DEBUG_MAGIC_TAG");
    if (pLocal1->n00 != 0x1020304)
    {
        return 0;
    }
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < 13, "eLocation >= 0 && eLocation < NUM_TOTAL_INVBODYLOCS");
    if (nArg2 < 0 || nArg2 >= 13)
    {
        return 0;
    }
    Object_140A6C8B0_1* pLocal2 = (Object_140A6C8B0_1*)Call_INVENTORY_GetGrid((Object_140A74310*)pLocal1, 0, (Object_140A74310_3*)g_00000001499A4C20);
    if (!pLocal2)
    {
        return 0;
    }
    void* pLocal3 = (void*)((long long*)pLocal2->p18)[nArg2];
    if (!pLocal3)
    {
        return 0;
    }
    sub_0000000140A75910((Object_140A75910_1*)pLocal1, (UNIT*)pLocal3, 0, nArg2, 0);
    return pLocal3;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F4C50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct UNIT
{
    char _unk0x00[0x10];
    int* pMonsterData;                      // 0x10
};

static __forceinline ItemData* UnitGetItemData(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A40170 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x18];
    int n20;                                // 0x18
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int ITEMSDataTestFlagsDebug(UNIT* hItem, int nArg2, int nArg3, void* pArg4)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 0;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 0;
    return ptItemData->n20 & nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140A4A4B0 {
static __forceinline int ITEMSDataTestFlagsDebug(void* a0, int a1, int a2, void* a3) { return dbg_140A40170::ITEMSDataTestFlagsDebug((dbg_140A40170::UNIT*)a0, a1, a2, (void*)a3); }

static __forceinline int sub_0000000140A4A4B0(void* pArg1)
{
    if (!pArg1)
        return 0;
    if (ITEMSDataTestFlagsDebug(pArg1, 256, 0x16A5, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp") || ITEMSDataTestFlagsDebug(pArg1, 0x4000, 0x16A5, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp"))
        return 0;
    return 1;
}

}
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
struct D2GameStrc;
struct D2InventoryStrc;
struct D2SkillsTxt;
struct UNIT;
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char _unk0x08[0x1C];
    int nParam1;                            // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
};

static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }
struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline D2InventoryStrc* Call_sub_0000000140236970(UNIT* a0, char const* a1, int a2) { return (D2InventoryStrc*)sub_0000000140236970((Unit*)a0); }
static __forceinline void* sub_0000000140A6C8B0(void* a0, int a1) { return (void*)dbg_140A6C8B0::sub_0000000140A6C8B0((void*)a0, a1); }
static __forceinline int ITEMS_CanBeEquipped(void* a0) { return dbg_140A4A4B0::sub_0000000140A4A4B0((void*)a0); }
int ITEMSIsA(UNIT*, int);   // 0x000000014022CD00
static __forceinline void UNITS_SetUnitFlag40(UNIT* a0, int a1) { dbg_1409F4490::UNITS_SetUnitFlag40((dbg_1409F4490::UNIT*)a0, a1); }
struct D2GameStrc;
struct D2UnitStrc;
int SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(D2GameStrc*, D2UnitStrc*, int, int);   // 0x00000001403FC980
static __forceinline int Call_SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(D2GameStrc* a0, UNIT* a1, int a2, int a3) { return (int)SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike((D2GameStrc*)a0, (D2UnitStrc*)a1, a2, a3); }

// 0x00000001403FCCC0
int SKILLS_SrvDo035_FistsOfFire_ClawsOfThunder_BladesOfIce(D2GameStrc* ptGame, UNIT* hUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* ptSkill = UNITS_GetUsedSkill(hUnit);
    if (!ptSkill)
        return 0;
    bool bFirst = ptSkill->nParam1 % 2 == 0;
    ptSkill->nParam1 = ptSkill->nParam1 + 1;
    void* hInventory = Call_sub_0000000140236970(hUnit, __FILE__, __LINE__);
    if (hInventory)
    {
        UNIT* hRight = (UNIT*)sub_0000000140A6C8B0(hInventory, 4);
        UNIT* hLeft = (UNIT*)sub_0000000140A6C8B0(hInventory, 5);
        if (hRight == hLeft || !hRight || !hLeft || !ITEMS_CanBeEquipped(hRight) || !ITEMS_CanBeEquipped(hLeft) || !ITEMSIsA(hRight, 45) || !ITEMSIsA(hLeft, 45))
        {
            UNITS_SetUnitFlag40(hUnit, 1);
            Call_SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(ptGame, hUnit, nSkillId, nSkillLevel);
            return 1;
        }
    }
    if (bFirst)
    {
        UNITS_SetUnitFlag40(hUnit, 0);
        Call_SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(ptGame, hUnit, nSkillId, nSkillLevel);
    }
    else
    {
        UNITS_SetUnitFlag40(hUnit, 1);
        Call_SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike(ptGame, hUnit, nSkillId, nSkillLevel);
    }
    return 1;
}
