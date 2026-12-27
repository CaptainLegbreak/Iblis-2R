#include <stdarg.h>
// The Debug build's source for this function (Iblis-2R-Debug 0x1409F82D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdarg>
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
#define D2HALT_() ((void)0)
namespace dbg_14090D300 {
struct ROOM;
struct Room;

static __forceinline int DungeonTestRoomTown(Room* pArg1)
{
    if (!pArg1)
        return 0;
    // room -> room ex -> level -> id
    struct L { char a[0x1F8]; int nId; }; struct E { char a[0x90]; L* pLevel; }; struct R { char a[0x18]; E* pEx; };
    switch (((R*)pArg1)->pEx->pLevel->nId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
}

}
namespace dbg_140391EC0 {
struct ROOM;
struct Room;
struct UNIT;

static __forceinline int DungeonTestRoomTown(Room* a0) { return dbg_14090D300::DungeonTestRoomTown((dbg_14090D300::Room*)a0); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }

static __forceinline int sub_0000000140391EC0(UNIT* pArg1)
{
    if (!pArg1)
        return 1;
    ROOM* pLocal1 = Call_UNITS_GetRoom(pArg1);
    if (!pLocal1)
        return 1;
    if (DungeonTestRoomTown((Room*)pLocal1))
        return 1;
    return 0;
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
    BC_ASSERT(hUnit);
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
namespace dbg_1409D6380 {
struct Object_1409D6380;
struct Object_1409D6380
{
    char _unk0x00[0x30];
    int n30;                            // 0x30
};

static __forceinline void* sub_00000001409D4A50(void* a0, int a1, int a2) { return (void*)dbg_1409D4A50::sub_00000001409D4A50((dbg_1409D4A50::UNIT*)a0, a1, a2); }

static __forceinline void sub_00000001409D6380(void* pArg1)
{
    Object_1409D6380* pLocal1 = (Object_1409D6380*)sub_00000001409D4A50(pArg1, 0, -1);
    if (pLocal1)
    {
        pLocal1->n30 = 5;
    }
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
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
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
namespace dbg_1409F46B0 {
static __forceinline void sub_00000001409F3A00(void* a0, int a1, int a2) { dbg_1409F3A00::sub_00000001409F3A00((void*)a0, a1, a2); }
struct D2UnitStrc;
void sub_0000000140262540(D2UnitStrc*);   // 0x0000000140262540
static __forceinline void Call_sub_0000000140262540(void* a0) { sub_0000000140262540((D2UnitStrc*)a0); }

static __forceinline void sub_00000001409F46B0(void* pArg1, int nArg2)
{
    if (nArg2 != 0)
        Call_sub_0000000140262540(pArg1);
    sub_00000001409F3A00(pArg1, 1, nArg2);
}

}
namespace dbg_1409F4720 {
struct UNIT;

static __forceinline void sub_00000001409F3A00(void* a0, int a1, int a2) { dbg_1409F3A00::sub_00000001409F3A00((void*)a0, a1, a2); }

static __forceinline void sub_00000001409F4720(UNIT* pArg1, int nArg2)
{
    sub_00000001409F3A00(pArg1, 2, nArg2);
}

}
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
    BC_ASSERT(hUnit);
    return SKILLS_GetUsedSkillFromSkillList(hUnit->pSkills);
}
#undef BC_ASSERT
}
namespace dbg_1409FF140 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_PLAYER = 0,
};
struct D2SkillStrc;
struct Object_1409FF140;
struct UNIT;
struct Object_1409FF140
{
    char _unk0x00[0x24];
    unsigned char an24[1];                  // 0x24
};
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                         // 0x0C
};

static __forceinline void* sub_00000001409D5A20(void* a0) { return (void*)dbg_1409D5A20::SKILLS_GetSkillsTxtRecordFromSkill((void*)a0); }

static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }

static __forceinline bool sub_00000001409FF140(UNIT* player)
{
    BC_ASSERT(player && UnitGetType(player) == UNIT_PLAYER);
    bool bLocal1 = false;
    Object_1409FF140* pLocal2;
    D2SkillStrc* pLocal3;
    switch (player->dwAnimMode)
    {
    case 4:
    case 9:
    case 19:
        bLocal1 = true;
        break;
    case 13:
        pLocal3 = UNITS_GetUsedSkill(player);
        pLocal2 = pLocal3 ? (Object_1409FF140*)sub_00000001409D5A20(pLocal3) : nullptr;
        bLocal1 = pLocal2 && pLocal2->an24[0] & g_dwBitMasks[4];
    }
    return bLocal1;
}
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Object_1409F82D0;
struct Object_1409F82D0_1;
struct Object_1409F82D0
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
};
struct Object_1409F82D0_1
{
    char _unk0x00[0x85];
    unsigned char a85[91];
    unsigned char aE0[1];
};

static __forceinline int sub_0000000140391EC0(UNIT* a0) { return dbg_140391EC0::sub_0000000140391EC0((dbg_140391EC0::UNIT*)a0); }
struct Unit;
void sub_000000014020EA50(Unit*);   // 0x000000014020EA50
static __forceinline void Call_sub_000000014020EA50(UNIT* a0) { sub_000000014020EA50((Unit*)a0); }
static __forceinline void sub_00000001409D6380(void* a0) { dbg_1409D6380::sub_00000001409D6380((void*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline void sub_00000001409F46B0(void* a0, int a1) { dbg_1409F46B0::sub_00000001409F46B0((void*)a0, a1); }
static __forceinline void sub_00000001409F4720(UNIT* a0, int a1) { dbg_1409F4720::sub_00000001409F4720((dbg_1409F4720::UNIT*)a0, a1); }
struct sub_00000001400D03A0_Object;
void UNITS_SetAnimStartFrame(sub_00000001400D03A0_Object*);   // 0x0000000140238090
static __forceinline void Call_UNITS_SetAnimStartFrame(void* a0) { UNITS_SetAnimStartFrame((sub_00000001400D03A0_Object*)a0); }
struct D2UnitStrc;
void sub_0000000140237A30(D2UnitStrc*);   // 0x0000000140237A30
static __forceinline void Call_sub_0000000140237A30(UNIT* a0) { sub_0000000140237A30((D2UnitStrc*)a0); }
static __forceinline bool sub_00000001409FF140(UNIT* a0) { return dbg_1409FF140::sub_00000001409FF140((dbg_1409FF140::UNIT*)a0); }
int sub_000000014023D330(UNIT*);   // 0x000000014023D330
struct D2TxtRecord_0000000140254330;
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned int);   // 0x0000000140254330
static __forceinline void* Call_sub_0000000140254330(unsigned char a0, unsigned int a1) { return (void*)sub_0000000140254330((unsigned char)a0, (unsigned int)a1); }

// 0x0000000140238380
int UNITS_ChangeAnimMode(void* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(pArg1 && UnitGetType((UNIT*)pArg1) != 5, "hUnit && UnitGetType(hUnit) != UNIT_ROOMTILE");
    if (!pArg1 || UnitGetType((UNIT*)pArg1) == 5)
    {
        return 0;
    }
    Object_1409F82D0* pLocal1 = (Object_1409F82D0*)pArg1;
    bool nLocal2 = pLocal1->n0C != nArg2 || (!UnitGetType((UNIT*)pArg1) && sub_00000001409FF140((UNIT*)pArg1) && nArg2 != 19);
    unsigned char nLocal3 = (!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet);
    if (nLocal2)
    {
        sub_00000001409F46B0(pArg1, 1);
        pLocal1->n0C = nArg2;
        if (UnitGetType((UNIT*)pArg1) == 2)
        {
            Object_1409F82D0_1* pLocal4 = (Object_1409F82D0_1*)Call_sub_0000000140254330(nLocal3, (!pArg1 ? 0xFFFFFFFFu : (unsigned int)((dbg_1409F3E10::UNIT*)pArg1)->dwClassId));
            if (!pLocal4->aE0[UnitGetMode((UNIT const*)pArg1)])
            {
                Call_sub_0000000140237A30((UNIT*)pArg1);
            }
            sub_00000001409F4720((UNIT*)pArg1, pLocal4->a85[UnitGetMode((UNIT const*)pArg1)]);
        }
        else
        {
            if (!UnitGetType((UNIT*)pArg1) && nArg2 == 5 && sub_0000000140391EC0((UNIT*)pArg1) && sub_000000014023D330((UNIT*)pArg1))
            {
                sub_00000001409D6380(pArg1);
            }
        }
        Call_sub_000000014020EA50((UNIT*)pArg1);
        Call_UNITS_SetAnimStartFrame(pArg1);
        return 1;
    }
    else
    {
        if (UnitGetType((UNIT*)pArg1) != 1 || pLocal1->n0C != 1)
        {
            sub_00000001409F46B0(pArg1, 1);
        }
    }
    return 0;
}
