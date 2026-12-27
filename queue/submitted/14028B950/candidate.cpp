// The Debug build's source for this function (Iblis-2R-Debug 0x140B00680) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1404AA3B0 {
static __forceinline void* sub_00000001404AA3B0(int* pArg1, int* pArg2)
{
    int* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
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
namespace dbg_140912380 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct ItemStatCostTxt;
struct D2StatListExStrc;
enum GameVersion : unsigned char;

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
static __forceinline GameVersion UNITS_GetDataSet(const UNIT* a0) { return (GameVersion)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline ItemStatCostTxt* Call_sub_00000001400DD5D0(GameVersion a0, int a1) { return (ItemStatCostTxt*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB70(StatList*, int, StatRecord*);   // 0x000000014020BB70
static __forceinline int Call_sub_000000014020BB70(D2StatListExStrc* a0, int a1, ItemStatCostTxt* a2) { return (int)sub_000000014020BB70((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int StatsGetCurrentStat(UNIT* hUnit, int nStat, unsigned short nLayer)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    GameVersion ver = UNITS_GetDataSet(hUnit);
    ItemStatCostTxt* ptData = Call_sub_00000001400DD5D0(ver, nStat);
    BC_ASSERT(ptData);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return Call_sub_000000014020BB70(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
}
struct UNIT;
struct Object_140B00680;
struct Object_140B00680_1;
struct Object_140B00680
{
    char _unk0x00[0x80];
    int n80;                            // 0x80
    int n84;                            // 0x84
    int n88;                            // 0x88
};
struct Object_140B00680_1
{
    int n00;                            // 0x00
};

static __forceinline void* bcMax(void* a0, void* a1) { return (void*)dbg_1404AA3B0::sub_00000001404AA3B0((int*)a0, (int*)a1); }
static __forceinline int StatsGetCurrentStat(UNIT* a0, int a1, unsigned short a2) { return dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct Record_14026DD20;
Record_14026DD20* sub_000000014026DD20(unsigned char, int, int, int);   // 0x000000014026DD20
static __forceinline void* Call_sub_000000014026DD20(unsigned char a0, int a1, int a2, int a3) { return (void*)sub_000000014026DD20((unsigned char)a0, a1, a2, a3); }

// 0x000000014028B950
int MONSTERS_GetHirelingResurrectionCost(void* pArg1, int nArg2, int nArg3)
{
    int nLocal1 = 0;
    int nLocal2 = StatsGetCurrentStat((UNIT*)pArg1, 12, 0);
    Object_140B00680* pLocal3 = (Object_140B00680*)Call_sub_000000014026DD20(UnitGetGameVersion((UNIT const*)pArg1), nArg2, nArg3, nLocal2);
    int nLocal7 = pLocal3 ? pLocal3->n80 : 15;
    int nLocal8 = pLocal3 ? pLocal3->n84 : 2;
    int nLocal9 = pLocal3 ? pLocal3->n88 : 0xC350;
    int nLocal10 = 1;
    nLocal8 = ((Object_140B00680_1*)bcMax(&nLocal10, &nLocal8))->n00;
    nLocal1 = nLocal2 * nLocal2 / nLocal8 * nLocal7;
    nLocal1 = nLocal1 < nLocal9 ? nLocal1 : nLocal9;
    return nLocal1;
}
