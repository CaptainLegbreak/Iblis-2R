// The Debug build's source for this function (Iblis-2R-Debug 0x140BFC7C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140914B70 {
struct D2StatListStrc;

struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline void* Call_sub_00000001400DD5D0(unsigned char a0, int a1) { return (void*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB00(StatList*, int, StatRecord*);   // 0x000000014020BB00
static __forceinline int Call_sub_000000014020BB00(void* a0, int a1, void* a2) { return (int)sub_000000014020BB00((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int STATLIST_GetBaseStatValue(unsigned char nArg1, D2StatListStrc* pArg2, int nArg3, unsigned short nArg4)
{
    if (!pArg2)
        return 0;
    void* pLocal1 = Call_sub_00000001400DD5D0(nArg1, nArg3);
    if (!pLocal1)
        return 0;
    D2StatListStrc* pLocal2 = pArg2;
    int nLocal3 = (nArg3 << 16) + (nArg4 & 0xFFFF);
    return Call_sub_000000014020BB00(pLocal2, nLocal3, pLocal1);
}

}
namespace dbg_1409162E0 {
struct D2StatListStrc;
struct D2ItemStatCostTxt;

#define STAT_MAKE(nStatId, nLayer) (((nStatId) << 16) + (nLayer))

D2ItemStatCostTxt* ITEMS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStatId);
int STATLIST_GetBaseStat(D2StatListStrc* pStatList, int nLayer_StatId, D2ItemStatCostTxt* pItemStatCostTxtRecord);

static __forceinline int STATLIST_GetBaseStatValue(unsigned char a0, D2StatListStrc* a1, int a2, unsigned short a3) { return dbg_140914B70::STATLIST_GetBaseStatValue((unsigned char)a0, (dbg_140914B70::D2StatListStrc*)a1, a2, (unsigned short)a3); }

static __forceinline int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    return STATLIST_GetBaseStatValue(nDataFlag, pStatList, nStatId, nLayer);
}
#undef STAT_MAKE
}
namespace dbg_140AF63E0 {
struct D2StatListStrc;

static __forceinline int STATLIST_GetStatValue(unsigned char a0, D2StatListStrc* a1, int a2, unsigned short a3) { return dbg_1409162E0::STATLIST_GetStatValue((unsigned char)a0, (dbg_1409162E0::D2StatListStrc*)a1, a2, (unsigned short)a3); }

static __forceinline bool sub_0000000140AF63E0(unsigned char nArg1, D2StatListStrc* pArg2, int* pArg3, int* pArg4)
{
    unsigned int nLocal1 = STATLIST_GetStatValue(nArg1, pArg2, 354, 0);
    int nLocal2 = STATLIST_GetStatValue(nArg1, pArg2, 353, 0);
    bool bLocal3 = nLocal1 != 0 && nLocal1 != -1 && nLocal2 == 3 ? true : false;
    if (pArg3)
        *pArg3 = bLocal3 ? nLocal2 : 6;
    if (pArg4)
        *pArg4 = bLocal3 ? nLocal1 : -1;
    return bLocal3;
}

}
struct D2StatListStrc;
struct Object_140C9ED20;
struct UNIT;
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char gameVersion;              // 0x106
    char _unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};

static __forceinline bool sub_0000000140AF63E0(unsigned char a0, D2StatListStrc* a1, int* a2, int* a3) { return dbg_140AF63E0::sub_0000000140AF63E0((unsigned char)a0, (dbg_140AF63E0::D2StatListStrc*)a1, (int*)a2, (int*)a3); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }

// 0x000000014036B940
UNIT* sub_000000014036B940(D2GameStrc* ptGame, UNIT* hUnit)
{
    UNIT* hTarget = nullptr;
    int nTargetId = -1;
    int nTargetType = 6;
    if (sub_0000000140AF63E0(ptGame->gameVersion, (D2StatListStrc*)hUnit, &nTargetType, &nTargetId))
        hTarget = (UNIT*)Call_sub_000000014032BC80((Object_140C9ED20*)ptGame, nTargetType, nTargetId);
    return hTarget;
}
