// The Debug build's source for this function (Iblis-2R-Debug 0x140EB4150) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <assert.h>
#include "D2Assert.h"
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
    BC_ASSERT(hUnit);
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
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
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
namespace dbg_140CC5730 {
struct D2AiControlStrc;
struct Object_140CC5730;
struct UNIT;
struct Object_140CC5730
{
    Object_140CC5730* p00;                  // 0x00
    Object_140CC5730* p08;                  // 0x08
};
struct D2AiControlStrc
{
    char _unk0x00[0x50];
    Object_140CC5730* p50;                  // 0x50
};

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }

static __forceinline void sub_0000000140CC5730(UNIT* pArg1, int nArg2, Object_140CC5730* pArg3)
{
    D2AiControlStrc* pLocal1 = CMNACCESS_GetMonsterUnk30(pArg1);
    if (!pLocal1)
        return;
    if (pArg3)
    {
        pLocal1->p50 = pArg3;
        return;
    }
    Object_140CC5730* pLocal2 = pLocal1->p50;
    if (!pLocal2)
        return;
    if (nArg2 < 0)
    {
        while (nArg2 != 0)
        {
            pLocal2 = pLocal2->p08;
            ++nArg2;
        }
    }
    else
    {
        while (nArg2 != 0)
        {
            pLocal2 = pLocal2->p00;
            --nArg2;
        }
    }
    pLocal1->p50 = pLocal2;
}

}
namespace dbg_140CC5110 {
struct Object_140CC5730;
struct UNIT;
struct Object_140CC5110;
struct Object_140CC5110_1;
struct Object_140CC5110
{
    char _unk0x00[0x10];
    unsigned char n10;                  // 0x10
};
struct Object_140CC5110_1
{
    char _unk0x00[0x10];
    unsigned char n10;                  // 0x10
};

struct Node_1402EEE00;
struct Unit_1402EEE00;
Node_1402EEE00* sub_00000001402EEE00(void*, Unit_1402EEE00*);   // 0x00000001402EEE00
static __forceinline void* Call_sub_00000001402EEE00(void* a0, UNIT* a1) { return (void*)sub_00000001402EEE00((void*)a0, (Unit_1402EEE00*)a1); }
static __forceinline void sub_0000000140CC5730(UNIT* a0, int a1, Object_140CC5730* a2) { dbg_140CC5730::sub_0000000140CC5730((dbg_140CC5730::UNIT*)a0, a1, (dbg_140CC5730::Object_140CC5730*)a2); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void sub_0000000140CC5110(void* pArg1, void* pArg2, Object_140CC5110_1* pArg3)
{
    Object_140CC5110* pLocal1 = (Object_140CC5110*)Call_sub_00000001402EEE00(pArg1, (UNIT*)pArg2);
    memcpy(&pLocal1->n10, &pArg3->n10, 24);
    sub_0000000140CC5730((UNIT*)pArg2, 0, (Object_140CC5730*)pLocal1);
}

}
namespace dbg_140CC5580 {
struct D2AiControlStrc;
struct Object_140CC5580;
struct UNIT;
struct Object_140CC5580
{
    Object_140CC5580* p00;                  // 0x00
    char _unk0x08[0x8];
    int n10;                                // 0x10
};
struct D2AiControlStrc
{
    char _unk0x00[0x50];
    Object_140CC5580* p50;                  // 0x50
};

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }

static __forceinline void* sub_0000000140CC5580(UNIT* pArg1, int nArg2, int nArg3)
{
    D2AiControlStrc* pLocal1 = CMNACCESS_GetMonsterUnk30(pArg1);
    if (!pLocal1)
        return nullptr;
    Object_140CC5580* pLocal2 = pLocal1->p50;
    if (!pLocal2)
        return nullptr;
    Object_140CC5580* pLocal3 = pLocal2->p00;
    while (pLocal3->n10 != nArg2 && pLocal3 != pLocal2)
    {
        pLocal3 = pLocal3->p00;
    }
    if (pLocal3->n10 != nArg2)
        pLocal3 = nullptr;
    else if (nArg3 != 0)
        pLocal1->p50 = pLocal3;
    return pLocal3;
}

}
namespace dbg_140C9B810 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C9B810;
struct Object_140C9B810
{
    char _unk0x00[0x148];
    void* p148;                         // 0x148
};

static __forceinline void* UnitGetEventList(void* hUnit)
{
    BC_ASSERT_TEXT(hUnit, "hUnit");
    if (!hUnit)
    {
        return 0;
    }
    Object_140C9B810* pLocal1 = (Object_140C9B810*)hUnit;
    return pLocal1->p148;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C94A50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2EventTimerStrc;
struct D2GameStrc;
struct UNIT;
struct D2EventTimerStrc
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    UNIT* pUnit;                            // 0x08
    char _unk0x10[0x8];
    int an18[1];                            // 0x18
    char _unk0x1C[0x1C];
    D2EventTimerStrc* pNext;                // 0x38
};

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }
static __forceinline void* UnitGetEventList(void* a0) { return (void*)dbg_140C9B810::UnitGetEventList((void*)a0); }

static __forceinline void EVENT_DeleteEvent(D2GameStrc* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    BC_ASSERT_TEXT(nArg3 != 14, "eEventType != EVENT_CALLBACK");
    D2EventTimerStrc* pLocal1 = (D2EventTimerStrc*)UnitGetEventList(pArg2);
    while (pLocal1)
    {
        D2EventTimerStrc* pLocal2 = pLocal1->pNext;
        BC_ASSERT_TEXT(pLocal1->pUnit == pArg2, "ptEvent->hUnit == hUnit");
        if (pLocal1->n00 == nArg3 && (nArg4 == 0 || pLocal1->an18[0] == nArg4))
            Call_sub_00000001402EB5B0(pArg1, pLocal1);
        pLocal1 = pLocal2;
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC98F0 {
struct D2GameStrc;
struct Game;
struct UNIT;
struct Unit;
struct Object_140CC98F0;
struct Object_140CC98F0
{
    char _unk0x00[0x170];
    int n170;                           // 0x170
};

void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310
static __forceinline void EVENT_DeleteEvent(D2GameStrc* a0, UNIT* a1, int a2, int a3) { dbg_140C94A50::EVENT_DeleteEvent((dbg_140C94A50::D2GameStrc*)a0, (dbg_140C94A50::UNIT*)a1, a2, a3); }

static __forceinline void sub_0000000140CC98F0(Object_140CC98F0* pArg1, void* pArg2, int nArg3)
{
    if (!nArg3)
    {
        nArg3 = 1;
    }
    EVENT_DeleteEvent((D2GameStrc*)pArg1, (UNIT*)pArg2, 2, 0);
    EVENT_SetEvent((Game*)pArg1, (Unit*)pArg2, 2, pArg1->n170 + nArg3, 0, 0, 0);
}

}
namespace dbg_1409F3F50 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x18];
    unsigned char nAct;                     // 0x18
};

static __forceinline unsigned char UnitGetAct(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->nAct;
}
#undef BC_ASSERT
}
namespace dbg_140E904D0 {
struct UNIT;

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }

static __forceinline int sub_0000000140E904D0(UNIT* pArg1, int nArg2, int nArg3)
{
    int nLocal1 = UnitGetGameX(pArg1) - nArg2;
    int nLocal2 = UnitGetGameY(pArg1) - nArg3;
    if (nLocal1 < 0)
        nLocal1 = -nLocal1;
    if (nLocal2 < 0)
        nLocal2 = -nLocal2;
    if (nLocal1 > nLocal2)
        return (nLocal2 + nLocal1 * 2) / 2;
    else
        return (nLocal1 + nLocal2 * 2) / 2;
}

}
namespace dbg_140EB5410 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UNITS_GetXPosition(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UNITS_GetYPosition(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline bool sub_00000001409F3F50(void* a0) { return (bool)dbg_1409F3F50::UnitGetAct((dbg_1409F3F50::UNIT*)a0); }
static __forceinline int sub_0000000140E904D0(void* a0, int a1, int a2) { return dbg_140E904D0::sub_0000000140E904D0((dbg_140E904D0::UNIT*)a0, a1, a2); }

static __forceinline int sub_0000000140EB5410(UNIT* hBaal, void* hTarget)
{
    BC_ASSERT(hBaal);
    BC_ASSERT(hTarget);
    if (sub_00000001409F3F50(hBaal) != sub_00000001409F3F50(hTarget))
        return 0;
    return (unsigned int)sub_0000000140E904D0(hTarget, UNITS_GetXPosition(hBaal), UNITS_GetYPosition(hBaal)) < 1020 ? 1 : 0;
}
#undef BC_ASSERT
}
struct Object_140EB4150;
struct UNIT;
struct Object_140EB4150
{
    void* _unk0x00[2];
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int _unk0x1C;
    void* _unk0x20[1];
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void sub_0000000140CC5110(void* a0, void* a1, void* a2) { dbg_140CC5110::sub_0000000140CC5110((void*)a0, (void*)a1, (dbg_140CC5110::Object_140CC5110_1*)a2); }
static __forceinline void* sub_0000000140CC5580(UNIT* a0, int a1, int a2) { return (void*)dbg_140CC5580::sub_0000000140CC5580((dbg_140CC5580::UNIT*)a0, a1, a2); }
static __forceinline void sub_0000000140CC98F0(void* a0, void* a1, int a2) { dbg_140CC98F0::sub_0000000140CC98F0((dbg_140CC98F0::Object_140CC98F0*)a0, (void*)a1, a2); }
void* sub_0000000140473600(void*, void*, void*, void*);   // 0x0000000140473600
static __forceinline void* Call_sub_0000000140473600(void* a0, void* a1, void* a2, void* a3, void* a4) { return sub_0000000140473600(a0, a1, a2, a3); }
static __forceinline int sub_0000000140EB5410(UNIT* a0, void* a1) { return dbg_140EB5410::sub_0000000140EB5410((dbg_140EB5410::UNIT*)a0, (void*)a1); }
int sub_00000001404740B0(void*, void*, void*, void*, int, int, void*);   // 0x00000001404740B0
void sub_0000000140475060(void*, void*, void*, void*, int, void*);   // 0x0000000140475060

// 0x0000000140475700
void sub_0000000140475700(void* pArg1, UNIT* pArg2, void** pArg3)
{
    int nLocal1 = 0;
    int nLocal2 = 0;
    void* pLocal3 = Call_sub_0000000140473600(pArg1, pArg2, &nLocal1, &nLocal2, (void*)sub_0000000140EB5410);
    void* pLocal4 = sub_0000000140CC5580(pArg2, 7, 0);
    if (!pLocal4)
    {
        Object_140EB4150 tLocal5;
        tLocal5.n10 = 7;
        tLocal5.n14 = UnitGetGameX(pArg2);
        tLocal5.n18 = UnitGetGameY(pArg2);
        sub_0000000140CC5110(pArg1, pArg2, &tLocal5);
        pLocal4 = sub_0000000140CC5580(pArg2, 7, 0);
    }
    void* pLocal6 = *pArg3;
    int nLocal7 = sub_00000001404740B0(pArg1, pArg2, pLocal6, pLocal3, nLocal1, nLocal2, pLocal4);
    sub_0000000140475060(pArg1, pArg2, pLocal6, pLocal3, nLocal7, pLocal4);
    sub_0000000140CC98F0(pArg1, pArg2, 25);
}
