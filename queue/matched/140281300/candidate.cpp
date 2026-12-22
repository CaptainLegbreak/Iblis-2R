#include "D2Assert.h"
// Actual source units/overlay projection: fields needed by complete primary and supported93847unpaired349020.
struct StatList
{
    char p0[0x1C];
    int flags;
    char p20[0x68 - 0x20];
    StatList* previous;
};
struct StatsEx
{
    char p0[0x1C];
    int flags;
    char p20[0xD0 - 0x20];
    StatList* last;
    StatList* set;
};
struct Unit
{
    int type, classId;
    unsigned id;
    char pC[0x88 - 0xC];
    StatsEx* stats;
    char p90[0x1BD - 0x90];
    unsigned char tableIndex;
};
struct D2DataTablesStrc
{
    char p0[0x1268];
    int nRecords_1268;
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];       // 0x141E14C40
struct D2StatListStrc;
D2StatListStrc* AllocState(unsigned int p0, unsigned int p1, int p2, unsigned int p3);   // 0x140253420
struct D2UnitStrc;
void Merge(D2UnitStrc* p0, D2StatListStrc* p1, int p2);   // 0x140253E30
// Canonical true source setter ABI; layer is ushort, not the older generic int declarations.
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short); // 0x140254220
struct D2UnitStrc;
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
inline unsigned char Dataset(Unit* u)
{
    if (u)
        return u->tableIndex;
    return 0;
}
inline const D2DataTablesStrc* Tables(unsigned char tableIndex)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    return g_aDataTables[tableIndex].pDataTables;
}
inline StatsEx* Stats(Unit* u)
{
    D2_ASSERT(u);
    return u->stats;
}
// non-original constant80 specialization of real StatsEx GetStatListFromUnitAndFlag/FindStatListByFlag. The genuine80 path selects pMyLastList(D0) and follows previous68; no other flag arms invented.
// Actual FindStatListByFlag helper boundary, specialized only for the observed flag80 path.
inline StatList* FindOverlayIn(StatsEx* stats)
{
    auto list = reinterpret_cast<StatList*>(stats);
    if (list)
    {
        if (list->flags < 0)
            list = stats->last;
        while (list)
        {
            if (list->flags & 0x80)
                return list;
            list = list->previous;
        }
    }
    return nullptr;
}
inline StatList* FindOverlay(Unit* u)
{
    auto stats = Stats(u);
    if (!stats || stats->flags >= 0)
        return nullptr;
    return FindOverlayIn(stats);
}
// Real primary D2Common_10534 body, StatsEx.cpp1128.
inline void Dirty(Unit* u)
{
    auto stats = u ? u->stats : nullptr;
    if (stats)
        stats->flags |= 0x100;
}
// Real primary StatsEx.cpp2779 leaf ignores nUnused; current real setter adds dataset and preserves its literal layer0.
inline int OverlayStat(unsigned char v, StatList* list, int stat, int value, int nUnused)
{
    return STATLIST_SetStatValue(v, list, stat, value, 0);
}
// Complete primary Units.cpp2034 +StatsEx source. Current326B entry uses signedDWORD count view1268 and ordinary null-dataset accessor; obsolete93847 narrow-count/assert sites absent.
// Full source thirdformal retained even though canonical callers use the two live slots; no input omission or clobber stub.
// 0x0000000140281300
void UNITS_SetOverlay(Unit* u, int overlay, int nUnused)
{ int k_overlay = overlay;
    const unsigned char tableIndex = Dataset(u);
    if (k_overlay < 0 || k_overlay >= Tables(tableIndex)->nRecords_1268)
        return;
    auto stats = Stats(u);
    if (!stats)
        return;
    StatList*& list = *(StatList**)&overlay; list = nullptr;
    if (stats->flags < 0)
    {
        list = stats->last;
        while (list)
        {
            if (list->flags & 0x80)
                break;
            list = list->previous;
        }
    }
    if (!list)
    {
        list = ((StatList*)AllocState(0x80, 0, u->type, (unsigned int)u->id));
        Merge((D2UnitStrc*)u, (D2StatListStrc*)list, 1);
    }
    Dirty(u);
    OverlayStat(Dataset(u), list, 0xB2, (unsigned short)k_overlay, nUnused);
    sub_00000001402AA2B0(reinterpret_cast<D2UnitStrc*>(u));
}
