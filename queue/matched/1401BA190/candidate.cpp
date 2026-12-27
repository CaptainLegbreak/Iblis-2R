// The Debug build's source for this function (Iblis-2R-Debug 0x1408A94D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140388900 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000140388900_Object;

struct sub_0000000140388900_UniquePtr
{
    sub_0000000140388900_Object* m_pointer;                   // +0x00

    sub_0000000140388900_Object* operator->() const;
};

__forceinline sub_0000000140388900_Object* sub_0000000140388900_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_140369110 {
struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x8];
    int n8;                                         // +0x8
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* m_pointer;

    __forceinline T* operator->() const { return (T*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline int sub_0000000140369110()
{
    return (*(TerrorZoneUniquePtr<D2TerrorZoneTableStrc>*)&g_0000000141D22448)->n8;
}

}
namespace dbg_14039D1F0 {
struct Object_14039D1F0;
struct Object_14039D1F0
{
    char _unk0x00[0x78];
    void* p78;                          // 0x78
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014039D1F0(void* pArg1)
{
    if (!pArg1)
    {
        return 0;
    }
    Object_14039D1F0* pLocal1 = (Object_14039D1F0*)pArg1;
    pLocal1 || (_wassert(L"ptUnit", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 0x75C), 0);
    return pLocal1->p78;
}
#undef _wassert
}
namespace dbg_14053BBD0 {
struct Object_14053BBD0;
struct Object_14053BBD0
{
    char _unk0x00[0x448];
    void* p448;                             // 0x448
};

static __forceinline void* sub_000000014039D1F0(void* a0) { return (void*)dbg_14039D1F0::sub_000000014039D1F0((void*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014053BBD0(void* pArg1)
{
    Object_14053BBD0* pLocal1 = (Object_14053BBD0*)sub_000000014039D1F0(pArg1);
    if (pLocal1)
    {
        (void)(pLocal1 || (_wassert((const wchar_t*)L"ptGfxInfo", (const wchar_t*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\Gfx.cpp", 0xCF2), 0));
        return pLocal1->p448;
    }
    return nullptr;
}
#undef _wassert
}
namespace dbg_1405F0F40 {
static __forceinline void* sub_000000014053BBD0(void* a0) { return (void*)dbg_14053BBD0::sub_000000014053BBD0((void*)a0); }

static __forceinline void* sub_00000001405F0F40(void* pArg1)
{
    void* pLocal1 = sub_000000014053BBD0(pArg1);
    return pLocal1;
}

}
namespace dbg_1405F1200 {
struct UNIT;
struct Object_1405F1200;
struct Object_1405F1200
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
};

static __forceinline void* sub_00000001405F0F40(UNIT* a0) { return (void*)dbg_1405F0F40::sub_00000001405F0F40((void*)a0); }

static __forceinline void GFXUTIL_SetMotionVectorA(void* pArg1, int nArg2, int nArg3, int nArg4)
{
    Object_1405F1200* pLocal1 = (Object_1405F1200*)sub_00000001405F0F40((UNIT*)pArg1);
    if (pLocal1)
    {
        pLocal1->n04 = nArg2 << 11;
        pLocal1->n08 = nArg3 << 11;
        pLocal1->n0C = nArg4 << 11;
    }
}

}
namespace dbg_1405F23F0 {
struct UNIT;

struct sub_00000001405F23F0_Record
{
    unsigned int dwFlags;                            // +0x00
};

static __forceinline void* sub_00000001405F0F40(UNIT* a0) { return (void*)dbg_1405F0F40::sub_00000001405F0F40((void*)a0); }

static __forceinline void sub_00000001405F23F0(UNIT* pUnit, int bSet)
{
    sub_00000001405F23F0_Record* pRecord = static_cast<sub_00000001405F23F0_Record*>(sub_00000001405F0F40(pUnit));
    if (pRecord)
    {
        if (bSet)
        {
            pRecord->dwFlags |= 0x20;
        }
        else
        {
            pRecord->dwFlags &= ~0x20;
        }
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
struct D2SkillStrc;
struct D2SkillsTxt;
struct Object_1401B5340;
struct UNIT;
struct D2SkillsTxt
{
    char _unk0x00[0x16C];
    int an16C[1];                           // 0x16C
};
struct D2SkillStrc
{
    char _unk0x00[0x24];
    unsigned int nParam1;                   // 0x24
};

static __forceinline int sub_0000000140369110() { return dbg_140369110::sub_0000000140369110(); }
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
struct Unit;
void PARTICLE_ResetGfxMotion(Unit*);   // 0x00000001400B25E0
static __forceinline void Call_PARTICLE_ResetGfxMotion(void* a0) { PARTICLE_ResetGfxMotion((Unit*)a0); }
static __forceinline void sub_00000001405F1200(void* a0, int a1, int a2, int a3) { dbg_1405F1200::GFXUTIL_SetMotionVectorA((void*)a0, a1, a2, a3); }
static __forceinline void sub_00000001405F23F0(UNIT* a0, int a1) { dbg_1405F23F0::sub_00000001405F23F0((dbg_1405F23F0::UNIT*)a0, a1); }
struct Unit;
Unit* sub_000000014017A050(Unit*, int, int);   // 0x000000014017A050
static __forceinline void* Call_sub_000000014017A050(void* a0, int a1, int a2) { return (void*)sub_000000014017A050((Unit*)a0, a1, a2); }
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc*, int, int);   // 0x00000001402554A0
static __forceinline void Call_sub_00000001402554A0(void* a0, int a1, int a2) { sub_00000001402554A0((D2UnitStrc*)a0, a1, a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline void UNITS_SetUnitFlag40(UNIT* a0, int a1) { dbg_1409F4490::UNITS_SetUnitFlag40((dbg_1409F4490::UNIT*)a0, a1); }
static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240

// 0x00000001401BA190
int SKILLSMON_TimedMissile(UNIT* pArg1, int nArg2, int nArg3)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    D2SkillsTxt* pLocal2 = (D2SkillsTxt*)Call_sub_0000000140067390(nLocal1, nArg2);
    if (!pLocal2)
        return 0;
    D2SkillStrc* pLocal3 = UNITS_GetUsedSkill(pArg1);
    if (!pLocal3)
        return 0;
    D2SkillStrc* pLocal4 = pLocal3;
    if (sub_0000000140369110() > pLocal4->nParam1)
    {
        Call_sub_00000001402554A0(pArg1, 12, 0);
        return 0;
    }
    UNIT* pLocal5 = (UNIT*)Call_sub_000000014017A050(pArg1, nArg2, nArg3);
    if (!pLocal5)
        return 0;
    Call_PARTICLE_ResetGfxMotion(pLocal5);
    int nLocal6 = sub_000000014028D240(nLocal1, (Object_1401B5340*)pArg1, pLocal2->an16C[0], nArg2, nArg3);
    sub_00000001405F1200(pLocal5, 0, 0, nLocal6);
    sub_00000001405F23F0(pLocal5, 1);
    UNITS_SetUnitFlag40(pArg1, 0);
    return 1;
}
