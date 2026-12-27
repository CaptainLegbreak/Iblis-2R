// The Debug build's source for this function (Iblis-2R-Debug 0x140F1A7A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409A5630 {
static __forceinline int sub_00000001409A5630(int nArg1, int nArg2)
{
    return nArg1 * 16 + nArg2;
}

}
namespace dbg_1419F3510 {
static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return pArg1[nArg2 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg2 & 7];
}

}
namespace dbg_1409A5180 {
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001409A5630(int a0, int a1) { return dbg_1409A5630::sub_00000001409A5630(a0, a1); }
static __forceinline int sub_00000001419F3510(unsigned char* a0, int a1) { return dbg_1419F3510::sub_00000001419F3510((unsigned char*)a0, a1); }

static __forceinline int sub_00000001409A5180(void** hQuestRecord, int nArg2, int nArg3)
{
    D2_ASSERT(hQuestRecord != nullptr);
    void** pLocal1 = hQuestRecord;
    int nLocal2 = sub_00000001409A5630(nArg2, nArg3);
    void* pLocal3 = *pLocal1;
    return sub_00000001419F3510((unsigned char*)pLocal3, nLocal2) ? 1 : 0;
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
namespace dbg_140C08760 {
struct D2InventoryStrc;
struct Object_1409F4B40;
struct Object_140C08760;
struct Object_140C08760
{
    char _unk0x00[0x104];
    unsigned char n104;                 // 0x104
};

struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline void* Call_sub_0000000140236970(Object_1409F4B40* a0, void* a1, int a2) { return (void*)sub_0000000140236970((Unit*)a0); }
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItemInInventory(Inventory*, unsigned int, unsigned char);   // 0x00000001402E4180
static __forceinline void* Call_ITEMS_FindQuestItemInInventory(D2InventoryStrc* a0, int a1, unsigned char a2) { return (void*)ITEMS_FindQuestItemInInventory((Inventory*)a0, (unsigned int)a1, (unsigned char)a2); }

static __forceinline void* sub_0000000140C08760(Object_140C08760* pArg1, void* pArg2, int nArg3)
{
    unsigned char nLocal1 = pArg1->n104;
    void* pLocal2 = Call_sub_0000000140236970((Object_1409F4B40*)pArg2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\Items.cpp", 0xC9D);
    return Call_ITEMS_FindQuestItemInInventory((D2InventoryStrc*)pLocal2, nArg3, nLocal1);
}

}
namespace dbg_140C9CF50 {
#define BC_ASSERT(...) ((void)0)
struct D2GameStrc;
struct UNIT
{
    char pad0x00[0xD8];
    D2GameStrc* pGame;   // +0xD8
};

static __forceinline D2GameStrc* SUNIT_GetGameFromUnit(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    UNIT* pUnit = hUnit;
    return pUnit->pGame;
}
#undef BC_ASSERT
}
namespace dbg_140DA0950 {
struct Object_140DA0950;
struct Object_140DA0950
{
    char _unk0x00[0x80];
    unsigned short n80;                 // 0x80
};

static __forceinline int QUESTS_QuickCheckPlayerGUID(Object_140DA0950* pArg1, int nArg2)
{
    int nLocal1 = 0;
    for (; nLocal1 < pArg1->n80; ++nLocal1)
    {
        if (((int*)pArg1)[nLocal1] == nArg2)
        {
            return 1;
        }
    }
    return 0;
}

}
struct D2GameStrc;
struct Object_140F1A7A0;
struct Object_140F1A7A0_1;
struct UNIT;
struct Object_140F1A7A0_1
{
    char _unk0x00[0xC0];
    unsigned char nC0;                      // 0xC0
    char _unk0xC1[0x83];
    unsigned char n144;                     // 0x144
};
struct Object_140F1A7A0
{
    char _unk0x00[0x14];
    unsigned char n14;                      // 0x14
    char _unk0x15[0xB];
    unsigned char n20;                      // 0x20
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline void* sub_0000000140C08760(void* a0, void* a1, int a2) { return (void*)dbg_140C08760::sub_0000000140C08760((dbg_140C08760::Object_140C08760*)a0, (void*)a1, a2); }
static __forceinline D2GameStrc* SUNIT_GetGameFromUnit(UNIT* a0) { return (D2GameStrc*)dbg_140C9CF50::SUNIT_GetGameFromUnit((dbg_140C9CF50::UNIT*)a0); }
static __forceinline int sub_0000000140DA0950(void* a0, int a1) { return dbg_140DA0950::QUESTS_QuickCheckPlayerGUID((dbg_140DA0950::Object_140DA0950*)a0, a1); }

// 0x00000001403CD6B0
bool sub_00000001403CD6B0(Object_140F1A7A0* pArg1, short nArg2, UNIT* pArg3, void* pArg4)
{
    int nLocal1 = sub_00000001409A5180(pArg4, 4, 13);
    int nLocal2 = sub_00000001409A5180(pArg4, 4, 0);
    int nLocal3 = sub_00000001409A5180(pArg4, 4, 1);
    if (nArg2 == 148)
    {
        void* pLocal4;
        if (pArg1->n14 == 4 && nLocal2 == 0 && nLocal3 == 0 && (pLocal4 = sub_0000000140C08760(SUNIT_GetGameFromUnit(pArg3), pArg3, 0x20736B62)))
            return true;
        if (pArg1->n14 == 1 && nLocal2 == 0 && nLocal3 == 0)
            return true;
        if (pArg1->n14 == 6 && nLocal1 == 1 && nLocal2 == 0)
            return true;
        if (nLocal3 != 0)
            return true;
    }
    else if (nArg2 == 265)
    {
        Object_140F1A7A0_1* pLocal5 = (Object_140F1A7A0_1*)(&pArg1->n20);
        if (sub_0000000140DA0950(&pLocal5->nC0, UnitGetIdEx(pArg3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a1q4.cpp", 0x4C5)) == 1)
            return true;
        if (!sub_0000000140DA0950(&pLocal5->n144, UnitGetIdEx(pArg3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a1q4.cpp", 0x4CA)) && nLocal1 != 0)
            return true;
    }
    return false;
}
