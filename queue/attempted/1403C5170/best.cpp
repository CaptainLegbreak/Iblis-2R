// Iblis-Codex: SKILLITEM_pSpell09_StaminaPotion (Source/D2Game/SKILLS/SkillItem.cpp).
#include "D2Assert.h"
#include <stdint.h>

struct Object_1402019A0;
struct Unit_140254A60;
struct Entry_140254A60;
struct Game;
struct StatRecord;
struct Record_14025BCE0;
struct D2ItemsTxt
{
    char aPad00[0x98];
    short wState;                           // 0x98
    short wCurseState[2];                   // 0x9A
    short wStat[3];                         // 0x9E
    unsigned int dwCalc[3];                 // 0xA4
    unsigned int dwLen;                     // 0xB0
};
struct D2DataTablesStrc
{
    char aPad00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* unused;                           // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2StatListStrc
{
    char aPad00[0x1C];
    unsigned int nFlags;                    // 0x1C
    int nState;                             // 0x20
    float fExpireFrame;                     // 0x24
};
typedef D2StatListStrc StatList;
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    char aPad00C[0x7C];
    StatList* stats;                        // 0x088
    char aPad090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2UnitStrc;
struct D2GameStrc
{
    char aPad000[0x106];
    unsigned char nDataSet;                 // 0x106
    char aPad107[0x69];
    int dwGameFrame;                        // 0x170
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
int sub_00000001402C1D60(unsigned char version, Object_1402019A0* owner, void* stats, unsigned offset);   // 0x00000001402C1D60
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nId);   // 0x0000000140254A60
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void SKILLS_RemoveStateAndRefreshPassives(unsigned char version, D2UnitStrc* u, int state, StatList* list);   // 0x00000001403AEE60
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfn)(D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int sub_00000001403B04B0(D2UnitStrc* pUnit, int nState, int bSelf);   // 0x00000001403B04B0
void Event(Game*, Unit*, int, unsigned, void*, int, int, int);   // 0x0000000140336310
StatRecord* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x0000000140254220
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

inline D2UnitStrc* Cast(Unit* p) { return reinterpret_cast<D2UnitStrc*>(p); }
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}
__forceinline int UNITS_GetClassId(Unit* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->classId;
    return nClassId;
}
__forceinline int ITEMMODS_EvaluateItemFormula(D2GameStrc* pGame, Unit* pUnit, Unit* pItem, unsigned int dwCalc)
{
    return sub_00000001402C1D60(pGame->nDataSet, reinterpret_cast<Object_1402019A0*>(pUnit), pItem, dwCalc);
}
__forceinline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* const pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* const pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, pRecord);
}
__forceinline void STATLIST_SetListExpireFrame(D2StatListStrc* pList, int nFrame)
{
    if (nFrame > 0)
        pList->nFlags |= 2;
    pList->fExpireFrame = (float)nFrame;
}

// A potion that sets a state for a time, with up to three stats; stamina is filled up at once.
// 0x00000001403C5170
bool sub_00000001403C5170(D2GameStrc* pGame, Unit* pUnit, Unit* pItem)
{
    D2ItemsTxt* const pItemsTxtRecord = reinterpret_cast<D2ItemsTxt*>(sub_000000014025BCE0(pGame->nDataSet, pItem ? pItem->classId : -1));
    if (!pItemsTxtRecord)
        return false;
    const short wState = pItemsTxtRecord->wState;
    if (wState <= 0 || wState >= DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount)
        return false;
    const int nState = wState;
    const int nLength = ITEMMODS_EvaluateItemFormula(pGame, pUnit, pItem, pItemsTxtRecord->dwLen);
    if (nLength <= 0)
        return false;

    int nRemaining = 0;
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState));
    if (pStatList)
    {
        nRemaining = (int)pStatList->fExpireFrame - pGame->dwGameFrame;
    }
    else
    {
        pStatList = AllocState(2, 0, !pUnit ? 6 : pUnit->type, !pUnit ? -1 : pUnit->id);
        if (!pStatList)
            return false;
        pStatList->nState = nState;
        sub_000000014029D1C0(Cast(pUnit), nState, 1);
        sub_0000000140255AD0(pStatList, reinterpret_cast<void (*)(D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives));
        Merge(Cast(pUnit), pStatList, 1);
    }
    sub_00000001403B04B0(Cast(pUnit), nState, 0);
    STATLIST_SetListExpireFrame(pStatList, pGame->dwGameFrame + nRemaining + nLength);
    Event(reinterpret_cast<Game*>(pGame), pUnit, 12, pGame->dwGameFrame + nRemaining + nLength, nullptr, 0, 0, 0);

    for (const short& nStatId : pItemsTxtRecord->wStat)
    {
        if (nStatId >= 0 && sub_00000001400F94C0(pGame->nDataSet, nStatId))
        {
            const int nValue = ITEMMODS_EvaluateItemFormula(pGame, pUnit, pItem, pItemsTxtRecord->dwCalc[&nStatId - pItemsTxtRecord->wStat]);
            if (nValue)
            {
                STATLIST_SetStatValue(pGame->nDataSet, pStatList, nStatId, nValue, 0);
                if (nStatId == 28 && nValue > 0)
                {
                    const int nMaxStamina = STATLIST_UnitGetStatValue(pUnit, 11);
                    if (STATLIST_UnitGetStatValue(pUnit, 10) < nMaxStamina)
                        STATLIST_SetUnitStat(pUnit, 10, nMaxStamina + 0x100, 0);
                }
            }
        }
    }
    return true;
}
